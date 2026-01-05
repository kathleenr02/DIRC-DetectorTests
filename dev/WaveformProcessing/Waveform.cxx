/*
* Waveform.cxx
* Implementation of the Waveform class for handling digitized waveform data.
    Author: Andrew Cheyne
    Date: 2025-12-17
*/



#include "Waveform.h"
#include <TGraph.h>
#include <TAxis.h>
#include <stdexcept>
#include <cmath>
#include <limits>

Waveform::Waveform()
    : fSamples(), fDt(1.0)
{
}

Waveform::Waveform(const std::vector<double>& samples, double dt)
    : fSamples(samples), fDt(dt)
{
}

std::vector<double>& Waveform::GetMutableSamples() {
    return fSamples;
}


size_t Waveform::Size() const {
    return fSamples.size();
}

double Waveform::GetSample(size_t i) const {
    return fSamples.at(i);
}

double Waveform::GetDt() const {
    return fDt;
}
void Waveform::SetDt(double dt) {
    fDt = dt;
}
void Waveform::Scale(double factor) {
    for (auto& s : fSamples)
        s *= factor;
}



const std::vector<double>& Waveform::GetSamples() const {
    return fSamples;
}

TGraph* Waveform::MakeGraph(const char* name) const {
    // Create a TGraph of the waveform
    const int n = fSamples.size();
    auto* gr = new TGraph(n);
    gr->SetName(name);
    for (int i = 0; i < n; ++i) {
        gr->SetPoint(i, i * fDt, fSamples[i]); // x = time, y = sample value
    }
    gr->GetXaxis()->SetTitle("Time (s)");
    gr->GetYaxis()->SetTitle("ADC Value");
    // gr->SetTitle("Waveform");
    return gr;  
}

double Waveform::ComputeBaseline(size_t nSamples) const {
    // Simple average over first nSamples
    if (nSamples == 0) {
        throw std::runtime_error("Number of samples for baseline computation must be greater than zero.");
    }
    if (nSamples > fSamples.size()) {
        throw std::runtime_error("Number of samples for baseline computation exceeds waveform size.");
    }

    double sum = 0.0;
    for (size_t i = 0; i < nSamples; ++i) {
        sum += fSamples[i];
    }
    return sum / nSamples;
}
double Waveform::ComputeBaselineRMS(size_t nSamples) const {
    // Compute RMS of first nSamples
    if (nSamples == 0) {
        throw std::runtime_error("Number of samples for baseline RMS computation must be greater than zero.");
    }
    if (nSamples > fSamples.size()) {
        throw std::runtime_error("Number of samples for baseline RMS computation exceeds waveform size.");
    }

    double mean = ComputeBaseline(nSamples);
    double sumSq = 0.0;
    for (size_t i = 0; i < nSamples; ++i) {
        double diff = fSamples[i] - mean;
        sumSq += diff * diff;
    }
    return std::sqrt(sumSq / nSamples);
}

Waveform Waveform::SubtractBaseline(size_t nSamplesForBaseline) const {
    if (nSamplesForBaseline == 0 || nSamplesForBaseline > fSamples.size()) {
        throw std::runtime_error("SubtractBaseline: invalid nSamplesForBaseline value.");
    }
    double baseline = ComputeBaseline(nSamplesForBaseline);
    std::vector<double> corrected;
    corrected.reserve(fSamples.size());
    for (double val : fSamples) {
        corrected.push_back(val - baseline);
    }
    return Waveform(corrected, fDt);
}

void Waveform::SetPulseWindow(size_t start, size_t end) {
    if (start >= end || end > fSamples.size()) {
        throw std::runtime_error("SetPulseWindow: invalid range");
    }
    fPulseStart = start;
    fPulseEnd = end;
}

Waveform::PulsePolarity Waveform::GetPulsePolarity() const {
    // Determine pulse polarity within the defined pulse window
    if (fPulseEnd == 0 || fPulseEnd > fSamples.size()) {
        throw std::runtime_error("GetPulsePolarity: invalid pulse window end");
    }

    double maxVal = -std::numeric_limits<double>::infinity();
    double minVal = std::numeric_limits<double>::infinity();

    for (double s : fSamples) {
        if (s > maxVal) maxVal = s;
        if (s < minVal) minVal = s;
    }
    if (std::abs(maxVal) >= std::abs(minVal)) {
        return PulsePolarity::Positive;
    } else {
        return PulsePolarity::Negative;
    }
}


// --- Peak detection ---
Waveform::PulsePeak Waveform::GetPeak() const {
    PulsePeak peak{0.0, 0};

    if (fSamples.empty()) return peak;

    // Use pulse window if set
    size_t start = (fPulseStart == 0 && fPulseEnd == 0) ? 0 : fPulseStart; // default to 0 if no window set
    size_t end = (fPulseEnd == 0) ? fSamples.size() : fPulseEnd; // default to size if no window end set

    PulsePolarity pol = GetPulsePolarity();

    if (pol == PulsePolarity::Positive) {
        double max_val = -std::numeric_limits<double>::infinity();
        size_t idx = start;
        for (size_t i = start; i < end; ++i) {
            if (fSamples[i] > max_val) {
                max_val = fSamples[i];
                idx = i;
            }
        }
        peak.amplitude = max_val;
        peak.index = idx;
    } else { // Negative
        double min_val = std::numeric_limits<double>::infinity();
        size_t idx = start;
        for (size_t i = start; i < end; ++i) {
            if (fSamples[i] < min_val) {
                min_val = fSamples[i];
                idx = i;
            }
        }
        peak.amplitude = min_val;
        peak.index = idx;
    }

    return peak;
}

double Waveform::IntegratePulse(size_t nSamplesAroundPeak) const {
    if (fSamples.empty()) return 0.0;

    auto peak = GetPeak();
    size_t start = (peak.index >= nSamplesAroundPeak) ? peak.index - nSamplesAroundPeak : 0;
    size_t end   = std::min(peak.index + nSamplesAroundPeak + 1, fSamples.size()); // +1 because exclusive

    double sum = 0.0;
    for (size_t i = start; i < end; ++i) {
        sum += fSamples[i];
    }

    return -sum;
}

double Waveform::GetCFDTime(double fraction) const {
    if (fSamples.empty()) return 0.0;

    auto peak = GetPeak();
    double target = peak.amplitude * fraction;

    // search from start of pulse window to peak
    size_t start = (fPulseStart == 0 && fPulseEnd == 0) ? 0 : fPulseStart; // default to 0 if no window set
    size_t end = peak.index;

    for (size_t i = start; i < end - 1; ++i) {
        double y0 = fSamples[i];
        double y1 = fSamples[i + 1];

        // check if target is between y0 and y1
        if ((y0 - target) * (y1 - target) <= 0) {
            // linear interpolation
            double t0 = i * fDt;
            double t1 = (i + 1) * fDt;
            double slope = (y1 - y0) / (t1 - t0);
            if (slope == 0) return t0; // avoid division by zero
            double cfdTime = t0 + (target - y0) / slope;
            return cfdTime;
        }
    }
    return 0.0; // target not found
}

double Waveform::GetMean() const {
    if (fSamples.empty()) return 0.0;
    double sum = 0.0;
    for (double s : fSamples) sum += s;
    return sum / static_cast<double>(fSamples.size());
}

double Waveform::GetMean(size_t start, size_t end) const {
    if (start >= end) {
        throw std::runtime_error("GetMean(start,end): invalid range");
    }
    if (end > fSamples.size()) {
        throw std::runtime_error("GetMean(start,end): range exceeds waveform size");
    }
    double sum = 0.0;
    for (size_t i = start; i < end; ++i) sum += fSamples[i];
    return sum / static_cast<double>(end - start);
}

size_t Waveform::CountSamplesAbove(double threshold) const {
    size_t cnt = 0;
    for (double s : fSamples) {
        if (s > threshold) ++cnt;
    }
    return cnt;
}

size_t Waveform::CountSamplesAbove(double threshold, size_t start, size_t end) const {
    if (start >= end) {
        throw std::runtime_error("CountSamplesAbove(start,end): invalid range");
    }
    if (end > fSamples.size()) {
        throw std::runtime_error("CountSamplesAbove(start,end): range exceeds waveform size");
    }
    size_t cnt = 0;
    for (size_t i = start; i < end; ++i) {
        if (fSamples[i] > threshold) ++cnt;
    }
    return cnt;
}

size_t Waveform::CountSamplesAboveNRMS(double nRMS, size_t nBaselineSamples) const {
    double rms = ComputeBaselineRMS(nBaselineSamples);
    return CountSamplesAbove(nRMS * rms);
}

size_t Waveform::CountSamplesAboveNRMS(double nRMS, size_t nBaselineSamples, size_t start, size_t end) const {
    double rms = ComputeBaselineRMS(nBaselineSamples);
    return CountSamplesAbove(nRMS * rms, start, end);
}

void Waveform::SetBestChannel(int ch) {
    fBestChannel = ch;
}

int Waveform::GetBestChannel() const {
    return fBestChannel;
}

bool Waveform::HasBestChannel() const {
    return fBestChannel >= 0;
}

bool Waveform::HasSignalAboveNSigma(double nSigma, size_t nBaseline, bool usePulseWindow) const {
    if (fSamples.empty()) return false;
    if (nBaseline == 0 || nBaseline > fSamples.size()) {
        throw std::runtime_error("HasSignalAboveNSigma: invalid nBaseline");
    }
    if (nSigma < 0) {
        throw std::runtime_error("HasSignalAboveNSigma: nSigma must be >= 0");
    }

    const double rms = ComputeBaselineRMS(nBaseline);
    if (rms <= 0) return false;

    // Important: if the waveform isn't baseline-subtracted, peak amplitude includes the baseline.
    // In typical usage you should call SubtractBaseline(nBaseline) before this.
    PulsePeak peak;
    if (usePulseWindow) {
        peak = GetPeak();
    } else {
        // temporarily treat full waveform as search window
        double maxVal = -std::numeric_limits<double>::infinity();
        double minVal =  std::numeric_limits<double>::infinity();
        size_t maxIdx = 0;
        size_t minIdx = 0;
        for (size_t i = 0; i < fSamples.size(); ++i) {
            const double s = fSamples[i];
            if (s > maxVal) { maxVal = s; maxIdx = i; }
            if (s < minVal) { minVal = s; minIdx = i; }
        }
        if (std::abs(maxVal) >= std::abs(minVal)) {
            peak = PulsePeak{maxVal, maxIdx};
        } else {
            peak = PulsePeak{minVal, minIdx};
        }
    }

    return std::abs(peak.amplitude) >= (nSigma * rms);
}