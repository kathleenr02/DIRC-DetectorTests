#include <TFile.h>
#include <TH1D.h>
#include <TH2D.h>
#include <TCanvas.h>
#include <TF1.h>
#include <TMath.h>
#include <iostream>
#include <string>
#include <vector>
#include <TMath.h>

// Example SIGNAL function for ROOT TF1
Double_t SIGNAL(Double_t *x, Double_t *par) {
    // par[0] = Q0 (pedestal mean)
    // par[1] = sigma0
    // par[2] = Q1 (single photoelectron peak)
    // par[3] = sigma1
    // par[4] = w (weight of pedestal)
    // par[5] = alpha (optional tail)
    // par[6] = mu (Poisson mean)
    // par[7] = scale factor (Nevents)
    
    double xx = x[0];
    
    double pedestal  = (1-par[4]) * par[7] * TMath::Gaus(xx, par[0], par[1], kTRUE);
    double signal    = par[7] * TMath::Gaus(xx, par[2]+par[0], par[3], kTRUE) * par[6];
    
    return pedestal + signal;
}

void FitPixelHistograms(const char* rootFile = "IntegralDistributions.root",
                        const char* outDir = "./GainPlots/",
                        int xMin = 107, int xMax = 109,
                        int yMin = 84,  int yMax = 86) {

    TFile* fin = TFile::Open(rootFile, "READ");
    if (!fin || fin->IsZombie()) {
        std::cerr << "Cannot open file: " << rootFile << std::endl;
        return;
    }

    // Optional: create a gain map
    TH2D* hGainMap = new TH2D("hGainMap", "Gain Map;X;Y;Gain",
                              xMax-xMin+1, xMin-0.5, xMax+0.5,
                              yMax-yMin+1, yMin-0.5, yMax+0.5);

    for (int x = xMin; x <= xMax; ++x) {
        for (int y = yMin; y <= yMax; ++y) {
            std::string histName = "hIntegral_X" + std::to_string(x) + "_Y" + std::to_string(y);
            TH1D* hIntegral = dynamic_cast<TH1D*>(fin->Get(histName.c_str()));
            if (!hIntegral) {
                std::cerr << "Histogram not found: " << histName << std::endl;
                continue;
            }

            TCanvas* c2 = new TCanvas("c2", "Integral Histogram", 800, 600);
    c2->cd();
    float qmin = -10.0f;
    float qmax = 50.0f;
    TH1D* hIntegral = new TH1D("hIntegral", "Pulse Integral Distribution", 400, qmin, qmax);
    tree->Draw("integral>>hIntegral"); // fill histogram from tree. goff means graphics off
    if (hIntegral) {
        // parameters analogous to FitChargeSpectrum
        Double_t minus_sigma    = 4.0;   // pedestal window low side
        Double_t plus_sigma     = 3.0;   // pedestal window high side
        Double_t integralgrenze = 2.0;   // threshold relative to pedestal mean

        Double_t totalentries = hIntegral->Integral();

        // 1) crude pedestal search window (tune if needed!)
        hIntegral->GetXaxis()->SetRangeUser(-5., 1.);
        Int_t hmax = hIntegral->GetMaximumBin();
        hIntegral->GetXaxis()->SetRange(hmax - 10, hmax + 3);
        hIntegral->Draw("hist");

        TF1 *g1 = new TF1("g1", "gaus");
        hIntegral->Fit(g1, "Q"); // quiet
        Double_t g1pos = g1->GetParameter(1);
        Double_t g1wid = g1->GetParameter(2);

        hIntegral->GetXaxis()->UnZoom();

        // 2) pedestal integral inside +/- sigmas
        hIntegral->GetXaxis()->SetRangeUser(g1pos - minus_sigma*g1wid, g1pos + plus_sigma*g1wid);
        Double_t ped_int1 = hIntegral->Integral();
        hIntegral->GetXaxis()->UnZoom();

        // 3) pedestal "tail" region to estimate w (we will fix it to 0 below, but keep the bookkeeping)
        hIntegral->GetXaxis()->SetRangeUser(g1pos + 2.*g1wid, g1pos + 50.*g1wid);
        Double_t ped_int2 = hIntegral->Integral();
        hIntegral->GetXaxis()->UnZoom();

        Double_t hmean = hIntegral->GetMean();
        Double_t hRMS  = hIntegral->GetRMS();

        cout << "pedpos = " << g1pos << endl;
        cout << "pedwid = " << g1wid << endl;
        cout << "pedint1 = " << ped_int1 << endl;
        cout << "mean = " << hmean << endl;
        cout << "RMS = " << hRMS << endl;
        cout << "pedint2 = " << ped_int2 << endl;

        // optional: charge estimate above threshold (as in FitChargeSpectrum)
        hIntegral->GetXaxis()->SetRangeUser(g1pos + integralgrenze, g1pos + 50.);
        Double_t chg = hIntegral->Integral() * hIntegral->GetMean();
        hIntegral->GetXaxis()->UnZoom();
        cout << "chg(est) = " << chg << endl;

        // 4) Poisson model fit using SIGNAL()
        TF1 *poi = new TF1("poisson", SIGNAL, -10., 250., 8);
        poi->SetParameter(0, g1pos);                // Q0
        poi->SetParameter(1, g1wid);                // sigma0
        poi->SetParameter(2, (hmean - g1pos));      // Q1
        poi->SetParameter(3, hRMS/2.);              // sigma1
        poi->SetParameter(4, ped_int2/(ped_int1+ped_int2)); // w (will be fixed to 0)
        poi->SetParameter(5, 0.05);                 // alpha (will be fixed to 0)
        poi->SetParameter(6, -TMath::Log(ped_int1/totalentries)); // mu
        poi->SetParameter(7, totalentries);         // Nevents scale

        poi->SetParName(0,"Q0");
        poi->SetParName(1,"#sigma0");
        poi->SetParName(2,"Q1");
        poi->SetParName(3,"#sigma1");
        poi->SetParName(4,"w");
        poi->SetParName(5,"#alpha");
        poi->SetParName(6,"#mu");
        poi->SetParName(7,"Nevents");

        // limits (same spirit as FitChargeSpectrum; adjust if your charge scale differs)
        poi->SetParLimits(0, -3., 3.);
        poi->SetParLimits(1,  0., 4.);
        poi->SetParLimits(2,  g1pos, 200.);
        poi->SetParLimits(3,  1., 35.);
        poi->SetParLimits(4,  0., 1.);
        poi->SetParLimits(5,  0., 1.);
        poi->SetParLimits(6,  0.0, 10);
        poi->SetParLimits(7,  0, 1.e9);

        // match your FitChargeSpectrum usage: no exp tail
        poi->FixParameter(4, 0);
        poi->FixParameter(5, 0);

        // do the fit (log-likelihood because histogram is counts)
        TFitResultPtr fitr = hIntegral->Fit("poisson", "SRL"); // S: return result, R: use range, L: likelihood
        Int_t status = int(fitr);
        cout << "status = " << status << endl;

        // retry loop (same idea)
        Double_t percent  = 0.08;
        Double_t percent0 = -1. * percent;
        Int_t num = 0;
        while (status != 0) {
            percent0 = -1. * percent0;
            if (percent > 0.) num++;
            percent = -1. * percent0 * double(num);

            poi->SetParameter(0, g1pos);
            poi->SetParameter(1, g1wid);
            poi->SetParameter(2, (hmean - g1pos) * (1. + percent));
            poi->SetParameter(3, 2.5);
            poi->SetParameter(6, -TMath::Log(ped_int1/totalentries) * (1. + percent));
            poi->SetParameter(7, totalentries);

            fitr = hIntegral->Fit("poisson", "SRL");
            status = int(fitr);
            if (TMath::Abs(percent) > 0.1) break;
        }

        // final draw
        hIntegral->SetTitle(Form("Integral Histogram - Ch %d at (%.0f, %.0f)", channel, x, y));
        hIntegral->GetXaxis()->SetTitle("Integral (pVs)");
        hIntegral->GetYaxis()->SetTitle("Counts");
        hIntegral->Draw("hist SAME");

        poi->SetLineColor(kBlue+2);
        poi->SetNpx(1000);
        poi->SetLineWidth(1);
        poi->Draw("same");

        if (poi){
            for (Int_t i = 0; i < 25; i++) {
                TF1 *poisexp = new TF1(Form("poisexp_%d",i), SIGEXP, -10., 250., 9);
                poisexp->SetParameter(0, poi->GetParameter(0));
                poisexp->SetParameter(1, poi->GetParameter(1));
                poisexp->SetParameter(2, poi->GetParameter(2));
                poisexp->SetParameter(3, poi->GetParameter(3));
                poisexp->SetParameter(4, poi->GetParameter(4));
                poisexp->SetParameter(5, poi->GetParameter(5));
                poisexp->SetParameter(6, poi->GetParameter(6));
                poisexp->SetParameter(7, poi->GetParameter(7));
                poisexp->SetParameter(8, double(i));
                poisexp->SetLineWidth(1);
                poisexp->SetNpx(1000);
                poisexp->SetLineColor(i+1);
                poisexp->Draw("same");
            }
        }

        double_t gain = poi->GetParameter(2) / 50 / 1.602e-7; // Q1 / e in pVs
        cout << "Gain = " << gain << endl;
        double_t gainmean = (hmean-g1pos) / 50 / 1.602e-7 ;
        cout << "Gain (mean) = " << gainmean << endl;
            // add the gain to the tree for this scan point

            c2->Draw();

            // Fill gain map
            hGainMap->SetBinContent(x - xMin + 1, y - yMin + 1, gain);

            // --- Step 8: Save ---
            c2->SaveAs(Form("%s/IntegralHistogram_X%d_Y%d.png", outDir, x, y));

            delete c2;
            delete poi;
        }
    }

    // Save gain map
    TFile fout("GainMap.root", "RECREATE");
    hGainMap->Write();
    fout.Close();

    fin->Close();
}
