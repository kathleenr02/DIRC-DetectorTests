#ifndef WAVEFORMIO_H
#define WAVEFORMIO_H

#include <string>
#include <vector>
#include "Waveform.h"

std::vector<Waveform> ReadWaveformsFromFile(
    const std::string& filename,
    size_t samplesPerWaveform = 1024,
    double dt = 1.0 // default time interval between samples to give in samples
);

// Efficiently count how many waveforms in a file contain a "real" pulse.
// Expected file format: flat list of samples (one value per sample), concatenated waveforms.
// Typical usage: baseline-subtract + peak-in-window, with the selection |peak| >= nSigma * baselineRMS.
size_t CountWaveformsAboveNSigmaInFile(
    const std::string& filename,
    double nSigma,
    size_t nBaseline = 50,
    size_t samplesPerWaveform = 1024,
    double dt = 1.0,
    bool subtractBaseline = true,
    bool usePulseWindow = true,
    size_t pulseWindowStart = 100,
    size_t pulseWindowEnd = 800,
    float adcLSB = 1.0f,
    size_t nWaveformsMax = 0 // 0 = no limit
);

#endif
