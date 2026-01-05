#include <TH1D.h>
#include <TCanvas.h>
#include <TF1.h>
#include <TMath.h>
#include <iostream>

#include "Waveform.h"
#include "WaveformIO.h"


Double_t SIGNAL(Double_t *x, Double_t *par)
{
    Double_t poi1 = 0.0;
    Double_t Q0   = par[0];
    Double_t sig0 = par[1];
    Double_t Q1   = par[2];
    Double_t sig1 = par[3];
    Double_t w    = par[4];
    Double_t a    = par[5];
    Double_t mu   = par[6];
    Double_t cont = par[7];

    Double_t sig0_2 = sig0*sig0;
    Double_t sig1_2 = sig1*sig1;

    for (Int_t i = 0; i < 25; i++) {
        Double_t Q_n    = Q0 + double(i)*Q1;
        Double_t sig_n2 = sig0_2 + double(i)*sig1_2;
        Double_t sig_n  = TMath::Sqrt(sig_n2);

        poi1 += TMath::PoissonI(double(i), mu)
             * ( (1.0 - w) * TMath::Gaus(x[0], Q_n, sig_n, kTRUE)
               + w * a / 2. * TMath::Exp(-a * (x[0] - Q_n - a*sig_n2))
               * ( TMath::Erf(TMath::Abs(Q0 - Q_n - a*sig_n2) / TMath::Sqrt(2.) / sig_n)
                 + TMath::Sign(1., x[0] - Q_n - a*sig_n2)
                 * TMath::Erf(TMath::Abs(x[0] - Q_n - a*sig_n2) / TMath::Sqrt(2.) / sig_n) ) );
    }
    return poi1 * cont;
}


Double_t SIGEXP(Double_t *x, Double_t *par)
{
    Double_t poi2 = 0.0;
    Double_t Q0   = par[0];
    Double_t sig0 = par[1];
    Double_t Q1   = par[2];
    Double_t sig1 = par[3];
    Double_t w    = par[4];
    Double_t a    = par[5];
    Double_t mu   = par[6];
    Double_t cont = par[7];

    Double_t sig0_2 = sig0*sig0;
    Double_t sig1_2 = sig1*sig1;

    Double_t Q_n    = Q0 + par[8]*Q1;
    Double_t sig_n2 = sig0_2 + par[8]*sig1_2;
    Double_t sig_n  = TMath::Sqrt(sig_n2);

    poi2 += TMath::PoissonI(par[8], mu)
          * ( (1.0 - w) * TMath::Gaus(x[0], Q_n, sig_n, kTRUE)
            + w * a / 2. * TMath::Exp(-a * (x[0] - Q_n - a*sig_n2))
            * ( TMath::Erf(TMath::Abs(Q0 - Q_n - a*sig_n2) / TMath::Sqrt(2.) / sig_n)
              + TMath::Sign(1., x[0] - Q_n - a*sig_n2)
              * TMath::Erf(TMath::Abs(x[0] - Q_n - a*sig_n2) / TMath::Sqrt(2.) / sig_n) ) );
    return poi2 * cont;
}

// -------------------- Fit single pixel (robust version) --------------------
void FitPixelHistogram(TH1D* hIntegral, int x, int y, int channel, const char* outDir = "./") {
    if (!hIntegral) return;

    // Canvas
    TCanvas* c2 = new TCanvas(Form("c2_%d_%d", x, y),
                              Form("Integral Histogram (%d,%d)", x, y), 800, 600);

    // --- Step 1: pedestal estimate ---
    hIntegral->GetXaxis()->SetRangeUser(-5., 1.);
    int hmax = hIntegral->GetMaximumBin();
    hIntegral->GetXaxis()->SetRange(hmax-10, hmax+3);

    TF1* gPed = new TF1("gPed","gaus");
    hIntegral->Fit(gPed,"Q"); // quiet
    double pedMean = gPed->GetParameter(1);
    double pedSigma = gPed->GetParameter(2);
    hIntegral->GetXaxis()->UnZoom();

    // --- Step 2: initial guesses from histogram ---
    double totalEntries = hIntegral->Integral();
    double hMean = hIntegral->GetMean();
    double hRMS = hIntegral->GetRMS();

    double Q1_guess = hMean - pedMean; // single PE estimate
    double sigma1_guess = hRMS/2.0;

    TF1* fPoi = new TF1("fPoi", SIGNAL, -10., 50., 8);
    fPoi->SetParameter(0, pedMean);         // Q0
    fPoi->SetParameter(1, pedSigma);        // sigma0
    fPoi->SetParameter(2, Q1_guess);        // Q1
    fPoi->SetParameter(3, sigma1_guess);    // sigma1
    fPoi->SetParameter(6, 0.5);             // mu
    fPoi->SetParameter(7, totalEntries);    // N

    // --- Step 3: parameter limits ---
    fPoi->SetParLimits(0, pedMean - 5*pedSigma, pedMean + 5*pedSigma);
    fPoi->SetParLimits(1, 0.01, 5*pedSigma);
    fPoi->SetParLimits(2, 0.1, 3*Q1_guess);
    fPoi->SetParLimits(3, 0.1, 3*sigma1_guess);
    fPoi->SetParLimits(6, 0.01, 5.0);     // mu
    fPoi->SetParLimits(7, 0.5*totalEntries, 2*totalEntries);

    fPoi->SetLineColor(kBlue+2);
    fPoi->SetLineWidth(2);
    fPoi->SetNpx(1000);

    // --- Step 4: Fit with retry ---
    TFitResultPtr fitr = hIntegral->Fit(fPoi,"SRL"); // likelihood fit
    int status = int(fitr);
    double scale = 0.1;
    int retry = 0;
    while (status != 0 && retry < 5) {
        retry++;
        fPoi->SetParameter(2, Q1_guess*(1 + scale*retry));
        fPoi->SetParameter(3, sigma1_guess*(1 + scale*retry));
        fPoi->SetParameter(6, 0.5*(1 + scale*retry));
        fitr = hIntegral->Fit(fPoi,"SRL");
        status = int(fitr);
    }

    if (status != 0) std::cout << "Fit still failed for pixel (" << x << "," << y << ")\n";

    // --- Step 5: Draw histogram and fit ---
    hIntegral->Draw("hist");
    fPoi->Draw("same");

    // --- Step 6: Draw individual PE peaks ---
    int nPEs = 5; // first 5 PEs
    for (int k=0; k<nPEs; ++k) {|
        TF1* peak = new TF1(Form("peak_%d_%d_%d", x, y, k), "gaus", -10., 50.);
        double Q0 = fPoi->GetParameter(0);
        double Q1 = fPoi->GetParameter(2);
        double sigma = sqrt(fPoi->GetParameter(1)*fPoi->GetParameter(1) + k*fPoi->GetParameter(3)*fPoi->GetParameter(3));
        double mu = fPoi->GetParameter(6);
        double N = fPoi->GetParameter(7) * TMath::Poisson(k, mu);

        peak->SetParameter(0, N);
        peak->SetParameter(1, Q0 + k*Q1);
        peak->SetParameter(2, sigma);
        peak->SetLineColor(k+1);
        peak->SetLineWidth(1);
        peak->Draw("same");
    }

    // --- Step 7: Gain calculation ---
    double gain = fPoi->GetParameter(2) / 50. / 1.602e-7;
    double gainMean = (hMean - pedMean)/50./1.602e-7;
    std::cout << "Pixel (" << x << "," << y << "), Gain = " << gain 
              << ", Gain(mean) = " << gainMean << std::endl;

    // --- Step 8: Save ---
    c2->SaveAs(Form("%s/IntegralHistogram_X%d_Y%d_Ch%d.png", outDir, x, y, channel));

    delete c2;
    delete gPed;
    delete fPoi;
}

// -------------------- Fit all pixel histograms in a range --------------------
void FitPixelHistogramsInRange(int xMin=106, int xMax=107, int yMin=70, int yMax=79,
                               int nCh = 32,
                               const char* baseDir = "/w/work5/home/nptest/MCP_scans/xmas/",
                               const char* outDir = "./") 
{
    constexpr int nSamplesAroundPeak = 7;
    constexpr double nbits = 12.0;
    constexpr double voltRange = 2.0;
    const double ADC_LSB = voltRange / pow(2.0, nbits);
    const double defaultDt = 0.2e-9; // 5 GHz sampling

    // Optional: 2D gain map
    TH2D* hGainMap = new TH2D("hGainMap","Gain Map;X;Y;Gain",
                              xMax-xMin+1, xMin-0.5, xMax+0.5,
                              yMax-yMin+1, yMin-0.5, yMax+0.5);

                                for (int x = xMin; x <= xMax; ++x) {
                                    for (int y = yMin; y <= yMax; ++y) {

                                        double bestIntegral = -1e9;
                                        int bestChannel = -1;
                                        std::vector<Waveform> topChannelWfs;

                                        // --- Loop over channels to find the best ---
                                        for (int ch = 0; ch < nCh; ++ch) {
                                            char filename[512];
                                            snprintf(filename, sizeof(filename),
                                                     "%s/pos_%d.00_%d.00_Ch__%d.txt", baseDir, x, y, ch);
                                            auto wfs = ReadWaveformsFromFile(filename);
                                            if (wfs.empty()) continue;

                                            double sumIntegral = 0.0;
                                            for (auto& wf : wfs) {
                                                auto& samples = wf.GetMutableSamples();
                                                double baseline = wf.ComputeBaseline(50);
                                                for (auto& v : samples) v -= baseline;
                                                wf.SetDt(defaultDt);
                                                double integral = wf.IntegratePulse(nSamplesAroundPeak);
                                                sumIntegral += integral * ADC_LSB * wf.GetDt() * 1e12; // convert to pVs
                                            }

                                            double meanIntegral = sumIntegral / wfs.size();
                                            if (meanIntegral > bestIntegral) {
                                                bestIntegral = meanIntegral;
                                                bestChannel = ch;
                                                topChannelWfs = wfs;
                                            }
                                            wfs.clear();
                                        }

                                        if (bestChannel < 0) continue; // no data for this pixel
                                        std::cout << "Pixel (" << x << "," << y << ") -> Best Ch: " 
                                                  << bestChannel << ", mean integral: " << bestIntegral << " pVs" << std::endl;

                                        // --- Build integral histogram for best channel ---
                                        if (!topChannelWfs.empty()) {
                                            TH1D* hIntegral = new TH1D(Form("hIntegral_X%d_Y%d", x, y),
                                                                       "Integral distribution;Integral (pVs);Counts",
                                                                       100, -10, 50);
                                            for (auto& wf : topChannelWfs) {
                                                auto& samples = wf.GetMutableSamples();
                                                double baseline = wf.ComputeBaseline(50);
                                                for (auto& v : samples) v -= baseline;
                                                wf.SetDt(defaultDt);
                                                double integral = wf.IntegratePulse(nSamplesAroundPeak);
                                                hIntegral->Fill(integral * ADC_LSB * wf.GetDt() * 1e12);
                                                
                                            }
                                            topChannelWfs.clear();

                                            // --- Fit and save ---
                                            FitPixelHistogram(hIntegral, x, y, bestChannel, outDir);

                                            // --- Fill gain map ---
                                            double gain = hIntegral->GetMean(); // crude, could use fPoi->GetParameter(2) if returned
                                            hGainMap->SetBinContent(x - xMin + 1, y - yMin + 1, gain);

                                            delete hIntegral;
                                    
                                        }
                                    }
                                }

    // --- Save gain map ---
    TFile fout(Form("%s/GainMap.root", outDir), "RECREATE");
    hGainMap->Write();
    fout.Close();
    delete hGainMap;

    std::cout << "All pixel fits completed." << std::endl;
}
