#include <cstdio>
#include <vector>
#include <cmath>
#include <iostream>

#include "TFile.h"
#include "TTree.h"

#include "Waveform.h"   // <-- your class

static constexpr int NSAMPLES = 1024;
static constexpr double DT = 0.2e-9; // 5 GHz

bool parseFilename(const char* path, float& x, float& y, int& ch)
{
    // pos_108.00_085.00_Ch__17.txt
    const char* fname = strrchr(path, '/');
    fname = fname ? fname + 1 : path;

    return sscanf(fname, "pos_%f_%f_Ch__%d", &x, &y, &ch) == 3;
}

void wavedump_txt2root(const char* txtFile,
                       const char* outFile,
                       int maxEvents = -1)
{
    // -----------------------------
    // Parse filename
    // -----------------------------
    float x = 0, y = 0;
    int channel = -1;

    if (!parseFilename(txtFile, x, y, channel)) {
        std::cerr << "ERROR: cannot parse filename " << txtFile << std::endl;
        return;
    }

    // -----------------------------
    // Open input
    // -----------------------------
    FILE* fin = fopen(txtFile, "r");
    if (!fin) {
        perror(txtFile);
        return;
    }

    // -----------------------------
    // ROOT output
    // -----------------------------
    TFile* fout = TFile::Open(outFile, "RECREATE");
    TTree* T = new TTree("T", "Waveform summary");

    int   event;
    float baseline;
    float noiseRMS;
    float peak;
    float absPeak;
    int   peakSample;
    float integral;

    T->Branch("x", &x, "x/F");
    T->Branch("y", &y, "y/F");
    T->Branch("channel", &channel, "channel/I");
    T->Branch("event", &event, "event/I");

    T->Branch("baseline", &baseline, "baseline/F");
    T->Branch("noiseRMS", &noiseRMS, "noiseRMS/F");
    T->Branch("peak", &peak, "peak/F");
    T->Branch("absPeak", &absPeak, "absPeak/F");
    T->Branch("peakSample", &peakSample, "peakSample/I");
    T->Branch("integral", &integral, "integral/F");

    // -----------------------------
    // Event loop
    // -----------------------------
    std::vector<float> samples(NSAMPLES);
    event = 0;

    while (true) {
        // read one waveform
        for (int i = 0; i < NSAMPLES; ++i) {
            if (fscanf(fin, "%f", &samples[i]) != 1) {
                goto done;
            }
        }

        Waveform wf(samples, DT);

        baseline   = wf.ComputeBaseline(30);
        noiseRMS   = wf.ComputeBaselineRMS(30);

        wf.SetPulseWindow(50, 800);

        auto pk = wf.GetPeak();
        peak        = pk.amplitude;
        absPeak     = std::abs(peak);
        peakSample  = pk.sample;

        integral = wf.IntegratePulse(7);

        T->Fill();
        event++;

        if (maxEvents > 0 && event >= maxEvents)
            break;
    }

done:
    std::cout << "Processed " << event << " events\n";

    fout->Write();
    fout->Close();
    fclose(fin);
}
