#include "Waveform.h"
#include "WaveformIO.h"

#include "TCanvas.h"
#include "TGraph.h"
#include "TPad.h"
#include "TLegend.h"

#include <vector>
#include <algorithm>
#include <iostream>

void DebugPixelWaveformsFiltered(double x=108, double y=85, size_t nWaveformsMax = 100) {

    const double fDt = 1.0 / 5e9;      // 5 GHz
    const float ADC_LSB = 1.0f / 4096.0f;
    const size_t nBaseline = 50;
    const size_t nPulseWindowStart = 100;
    const size_t nPulseWindowEnd   = 800;
    const double thresholdFactor = 10.0;

    std::vector<int> channels;
    for (int ch = 0; ch <= 31; ++ch) channels.push_back(ch);

    // -----------------------
    // Count passing waveforms per channel
    // -----------------------
    struct ChannelInfo {
        int ch;
        size_t nPassed;
        std::vector<Waveform> passedWfs;
    };
    std::vector<ChannelInfo> channelData;

    for (int ch : channels) {
        char fname[512];
        // sprintf(fname, "/w/work5/home/nptest/MCP_scans/Photek_1mm-16-12-2025__12_16/pos_%.2f_%.2f_Ch__%d.txt", x, y, ch);
        sprintf(fname, "/w/work5/home/nptest/MCP_scans/Photek_1mm-11-12-2025__09_31/pos_%.2f_%.2f_Ch__%d.txt", x, y, ch);
        // sprintf(fname, "/w/work5/home/nptest/MCP_scans/test/pos_%.2f_%.2f_Ch__%d.txt", x, y, ch);

        auto wfs = ReadWaveformsFromFile(fname);
        if (wfs.empty()) continue;

        ChannelInfo info;
        info.ch = ch;
        info.nPassed = 0;

        for (auto &wfRaw : wfs) {
            auto samples = wfRaw.GetSamples();
            for (auto &s : samples) s *= ADC_LSB;

            Waveform wf(samples, fDt);
            double noiseRMS = wf.ComputeBaselineRMS(nBaseline);
            wf = wf.SubtractBaseline(nBaseline);
            wf.SetPulseWindow(nPulseWindowStart, nPulseWindowEnd);

            auto peak = wf.GetPeak();
            double absPeak = std::abs(peak.amplitude);
            if (absPeak < thresholdFactor * noiseRMS) continue;

            info.passedWfs.push_back(wf);
            info.nPassed++;
            if (info.nPassed >= nWaveformsMax) break;
        }

        if (info.nPassed > 0) channelData.push_back(info);
    }

    if (channelData.empty()) {
        std::cout << "No waveforms passed the RMS threshold at this pixel." << std::endl;
        return;
    }

    // -----------------------
    // Select top 5 channels by number of passing waveforms
    // -----------------------
    std::sort(channelData.begin(), channelData.end(),
              [](const ChannelInfo &a, const ChannelInfo &b){ return a.nPassed > b.nPassed; });

    size_t nTop = std::min(size_t(5), channelData.size());

    // -----------------------
    // Create canvas and divide
    // -----------------------
    TCanvas* c = new TCanvas("cDebug", Form("Pixel x=%.1f y=%.1f", x, y), 1600, 800);
    c->Divide(nTop, 1);

    for (size_t i = 0; i < nTop; ++i) {
        auto &info = channelData[i];
        c->cd(i+1);

        TLegend* leg = new TLegend(0.7,0.7,0.9,0.9);
        leg->SetBorderSize(0);

        for (size_t j = 0; j < info.passedWfs.size(); ++j) {
            TGraph* gr = info.passedWfs[j].MakeGraph(Form("gr_%d_%zu", info.ch, j));
            gr->SetLineColor(kBlue + (j%9));
            gr->SetLineWidth(1);
            if (j==0) {
                gr->SetTitle(Form("Channel %d - top %zu of %zu;Sample;Voltage [V]", 
                                  info.ch, i+1, nTop));
                gr->Draw("AL");
            } else {
                gr->Draw("L SAME");
            }
            leg->AddEntry(gr, Form("WF %zu", j), "l");
        }

        leg->Draw();

        std::cout << "Channel " << info.ch << ": " << info.nPassed 
                  << " waveforms passed RMS threshold." << std::endl;
    }

    c->Update();
}
