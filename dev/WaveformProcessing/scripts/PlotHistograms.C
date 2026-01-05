#include "Waveform.h"
#include "WaveformIO.h" // your ReadWaveformsFromFile function

#include <TFile.h>
#include <TH1D.h>
#include <TCanvas.h>
#include <vector>
#include <iostream>

void PlotHistograms(const char* filename = "/w/work5/home/nptest/MCP_scans/xmas/pos_107.00_74.00_Ch__30.txt") {

    auto wfs = ReadWaveformsFromFile(filename);
    if (wfs.empty()) {
        std::cerr << "No waveforms found in file!" << std::endl;
        return;
    }
    
    // --- Create histograms ---
    TH1D* hCharge      = new TH1D("hCharge", "Integrated charge;pV*s;Counts", 800, -20, 80);

    // --- ADC / dt parameters ---
    const double nbits = 12.0;
    const double voltRange = 2.0;       // 2 V full scale
    const double ADC_LSB = voltRange / pow(2.0, nbits); // volts per ADC count
    const double defaultDt = 0.2e-9;    // 5 GHz sampling → 0.2 ns
       
    // --- Loop over events ---
    for (auto& wf : wfs) {
        // Make samples mutable
        auto& samples = wf.GetMutableSamples();

        // Baseline
        double baseline    = wf.ComputeBaseline(50);
        double baselineRMS = wf.ComputeBaselineRMS(50);

        // Subtract baseline in-place
        for (auto& v : samples) v -= baseline;

        // Set waveform dt (must be done before integrating in time units)
        wf.SetDt(defaultDt);
        // 7-sample integral around peak → convert to pV·s
        double integral = wf.IntegratePulse(7);           // sum of samples
        double integral_pVs = integral * ADC_LSB * wf.GetDt() * 1e12; // pV*s
        hCharge->Fill(integral_pVs);
    }

    // --- Draw histograms ---
    TCanvas* c = new TCanvas("c", "Waveform Histograms", 1200, 800);
    hCharge->Draw();
    c->Update();

    // --- Save histograms ---
    TFile outFile("charge_spectrum.root", "RECREATE");
    hCharge->Write();
    outFile.Close();
}
