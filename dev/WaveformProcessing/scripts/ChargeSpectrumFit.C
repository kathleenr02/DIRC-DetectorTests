#include "Waveform.h"
#include "WaveformIO.h"

#include <TFile.h>
#include <TH1D.h>
#include <TCanvas.h>
#include <TF1.h>
#include <TMath.h>
#include <TLatex.h>
#include <iostream>

// ============================================================
// Poisson SPE model (Gaussian only, no exponential tail)
// ============================================================
Double_t SPE_Poisson(Double_t *x, Double_t *par)
{
    // Parameters
    Double_t Q0   = par[0]; // pedestal position
    Double_t s0   = par[1]; // pedestal sigma
    Double_t Q1   = par[2]; // SPE charge
    Double_t s1   = par[3]; // SPE sigma
    Double_t mu   = par[4]; // mean p.e.
    Double_t norm = par[5]; // normalization

    Double_t sum = 0.0;

    for (int n = 0; n < 10; ++n) {
        Double_t Qn   = Q0 + n * Q1;
        Double_t sig  = TMath::Sqrt(s0*s0 + n*s1*s1);

        sum += TMath::Poisson(n, mu) *
               TMath::Gaus(x[0], Qn, sig, kTRUE);
    }

    return norm * sum;
}

Double_t SPE_Component(Double_t *x, Double_t *par)
{
    // par[0] = Q0
    // par[1] = s0
    // par[2] = Q1
    // par[3] = s1
    // par[4] = mu
    // par[5] = norm
    // par[6] = n (fixed)

    int n = int(par[6]);

    Double_t Qn  = par[0] + n * par[2];
    Double_t sig = TMath::Sqrt(par[1]*par[1] + n*par[3]*par[3]);

    return par[5] *
           TMath::Poisson(n, par[4]) *
           TMath::Gaus(x[0], Qn, sig, kTRUE);
}
bool FitWithRetry(TH1D* h, TF1* f, int maxTries = 10)
{
    for (int i = 0; i < maxTries; ++i) {

        TFitResultPtr r = h->Fit(f, "SRLQ");

        if (r.Get() && r->IsValid()) {
            std::cout << "Fit converged after "
                      << i+1 << " attempt(s)\n";
            return true;
        }

        // --- perturb sensitive parameters ---
        double Q1 = f->GetParameter(2);
        double s1 = f->GetParameter(3);
        double mu = f->GetParameter(4);

        double scale = 1.0 + 0.15 * (i+1);

        f->SetParameter(2, Q1 * scale);
        f->SetParameter(3, s1 * (0.8 + 0.1*i));
        f->SetParameter(4, mu * (0.7 + 0.15*i));

        std::cout << "Retry " << i+1
                  << "  Q1=" << f->GetParameter(2)
                  << "  mu=" << f->GetParameter(4)
                  << std::endl;
    }

    std::cout << "Fit failed after all retries\n";
    return false;
}


// ============================================================
// Main macro
// ============================================================
void ChargeSpectrumFit(
    const char* filename =
    "/w/work5/home/nptest/MCP_scans/xmas/pos_107.00_74.00_Ch__30.txt")
{
    // ------------------------------------------------------------
    // Read waveforms
    // ------------------------------------------------------------
    auto wfs = ReadWaveformsFromFile(filename);
    if (wfs.empty()) {
        std::cerr << "No waveforms found!" << std::endl;
        return;
    }

    // ------------------------------------------------------------
    // Histogram
    // ------------------------------------------------------------
    TH1D* hQ = new TH1D("hQ",
        "Charge spectrum;Charge [pV#upoints];Counts",
        800, -20, 80);

    // ADC / timing
    const double nbits     = 12.0;
    const double voltRange = 2.0;
    const double ADC_LSB   = voltRange / TMath::Power(2.0, nbits);
    const double dt        = 0.2e-9;

    // ------------------------------------------------------------
    // Charge extraction
    // ------------------------------------------------------------
    for (auto& wf : wfs) {

        auto& samples = wf.GetMutableSamples();

        double baseline = wf.ComputeBaseline(50);

        for (auto& v : samples)
            v -= baseline;

        wf.SetDt(dt);

        double sumADC = wf.IntegratePulse(7);
        double charge_pVs = sumADC * ADC_LSB * dt * 1e12;

        hQ->Fill(charge_pVs);
    }

    // ------------------------------------------------------------
    // Pedestal fit
    // ------------------------------------------------------------
    hQ->GetXaxis()->SetRangeUser(-5, 5);

    TF1* gPed = new TF1("gPed", "gaus", -5, 5);
    hQ->Fit(gPed, "RQ");

    double Q0 = gPed->GetParameter(1);
    double s0 = gPed->GetParameter(2);

    hQ->GetXaxis()->UnZoom();

    // ------------------------------------------------------------
    // Initial estimates
    // ------------------------------------------------------------
    double mean = hQ->GetMean();
    double rms  = hQ->GetRMS();

    double Q1 = mean - Q0;
    double s1 = rms / 2.0;

    double Nped = gPed->Integral(Q0 - 2*s0, Q0 + 2*s0)
                  / hQ->GetBinWidth(1);
    double Ntot = hQ->Integral();

    double mu = -TMath::Log(Nped / Ntot);

    // ------------------------------------------------------------
    // Full SPE fit
    // ------------------------------------------------------------
    TF1* fSPE = new TF1("fSPE", SPE_Poisson, -10, 80, 6);

    fSPE->SetParNames("Q0","#sigma0","Q1","#sigma1","#mu","Norm");

    fSPE->SetParameters(Q0, s0, Q1, s1, mu, Ntot);

    fSPE->SetParLimits(0, Q0-2, Q0+2);
    fSPE->SetParLimits(1, 0.1*s0, 5*s0);
    fSPE->SetParLimits(2, 1, 50);
    fSPE->SetParLimits(3, 0.1, 20);
    fSPE->SetParLimits(4, 0.001, 10);
    fSPE->SetParLimits(5, 0.1*Ntot, 10*Ntot);

    bool ok = FitWithRetry(hQ, fSPE, 8);
    if (!ok) {
    std::cerr << "WARNING: fit did not converge\n";
    }


    // ------------------------------------------------------------
    // Plot
    // ------------------------------------------------------------
    TCanvas* c = new TCanvas("c","Charge spectrum",800,600);
    c->SetLogy();

    hQ->Draw("hist");
    fSPE->SetLineColor(kRed);
    fSPE->SetLineWidth(2);
    fSPE->Draw("same");


    // components
    const int maxPE = 6;   // how many p.e. peaks to draw

    TF1* fComp[maxPE];

    for (int n = 0; n < maxPE; ++n) {

        fComp[n] = new TF1(Form("fPE_%d", n),
                        SPE_Component,
                        -10, 80, 7);

        // Copy parameters from main fit
        fComp[n]->SetParameter(0, fSPE->GetParameter(0)); // Q0
        fComp[n]->SetParameter(1, fSPE->GetParameter(1)); // s0
        fComp[n]->SetParameter(2, fSPE->GetParameter(2)); // Q1
        fComp[n]->SetParameter(3, fSPE->GetParameter(3)); // s1
        fComp[n]->SetParameter(4, fSPE->GetParameter(4)); // mu
        fComp[n]->SetParameter(5, fSPE->GetParameter(5)); // norm
        fComp[n]->SetParameter(6, n);                      // n p.e.

        fComp[n]->FixParameter(6, n);

        fComp[n]->SetNpx(1000);
        fComp[n]->SetLineWidth(2);
        fComp[n]->SetLineStyle(2);
        fComp[n]->SetLineColor(kGray+2);
        // fComp[n]->SetMinimum(1e-9);


        fComp[n]->Draw("same");
    }


    // ------------------------------------------------------------
    // Results
    // ------------------------------------------------------------
    double gain =
        fSPE->GetParameter(2) / 50.0 / 1.6e-7;
    std::cout << "Gain = " << gain << std::endl;
    double gainMean =
        (hQ->GetMean() - fSPE->GetParameter(0))
        / 50.0 / 1.6e-7;
    std::cout << "Gain (mean) = " << gainMean << std::endl;


    TLatex lat;
    lat.SetNDC();
    lat.SetTextSize(0.04);

    lat.DrawLatex(0.55,0.85,Form("Gain = %.3g", gainMean));
    lat.DrawLatex(0.55,0.78,Form("#mu = %.3g", fSPE->GetParameter(4)));
    lat.DrawLatex(0.55,0.71,Form("Q_{1} - Q_{0} = %.2f pVs", fSPE->GetParameter(2) - fSPE->GetParameter(0)));

    c->Update();
}
