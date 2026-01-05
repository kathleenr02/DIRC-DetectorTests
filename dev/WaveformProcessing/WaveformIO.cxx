#include "WaveformIO.h"

#include <fstream>
#include <iostream>

size_t CountWaveformsAboveNSigmaInFile(
    const std::string& filename,
    double nSigma,
    size_t nBaseline,
    size_t samplesPerWaveform,
    double dt,
    bool subtractBaseline,
    bool usePulseWindow,
    size_t pulseWindowStart,
    size_t pulseWindowEnd,
    float adcLSB,
    size_t nWaveformsMax
) {
    size_t nPassed = 0;
    size_t nTotal = 0;

    std::vector<double> buffer;
    buffer.reserve(samplesPerWaveform);

    std::ifstream infile(filename);
    if (!infile.is_open()) {
        std::cerr << "Error: could not open file " << filename << std::endl;
        return 0;
    }

    double value;
    while (infile >> value) {
        buffer.push_back(static_cast<double>(value) * static_cast<double>(adcLSB));

        if (buffer.size() == samplesPerWaveform) {
            ++nTotal;

            Waveform wf(buffer, dt);
            if (usePulseWindow) {
                wf.SetPulseWindow(pulseWindowStart, pulseWindowEnd);
            }
            if (subtractBaseline) {
                wf = wf.SubtractBaseline(nBaseline);
                if (usePulseWindow) {
                    wf.SetPulseWindow(pulseWindowStart, pulseWindowEnd);
                }
            }

            if (wf.HasSignalAboveNSigma(nSigma, nBaseline, usePulseWindow)) {
                ++nPassed;
            }

            buffer.clear();

            if (nWaveformsMax > 0 && nTotal >= nWaveformsMax) break;
        }
    }

    if (!buffer.empty()) {
        std::cerr << "Warning: incomplete waveform with "
                  << buffer.size()
                  << " samples ignored." << std::endl;
    }

    return nPassed;
}

std::vector<Waveform> ReadWaveformsFromFile(
    const std::string& filename,
    size_t samplesPerWaveform,
    double dt
) {
    std::vector<Waveform> waveforms;
    std::vector<double> buffer;
    buffer.reserve(samplesPerWaveform);

    std::ifstream infile(filename);
    if (!infile.is_open()) {
        std::cerr << "Error: could not open file " << filename << std::endl;
        return waveforms;
    }

    double value;
    while (infile >> value) {
        buffer.push_back(value);

        if (buffer.size() == samplesPerWaveform) {
            waveforms.emplace_back(buffer, dt);
            buffer.clear();
        }
    }

    if (!buffer.empty()) {
        std::cerr << "Warning: incomplete waveform with "
                  << buffer.size()
                  << " samples ignored." << std::endl;
    }

    return waveforms;
}
