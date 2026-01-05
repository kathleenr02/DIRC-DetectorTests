/* 
 * Waveform.h
 * 
 * Definition of the Waveform class for handling digitized waveform data.
 *
 */

#ifndef WAVEFORM_H
#define WAVEFORM_H


#include <vector>
#include <TGraph.h>
#include <TAxis.h>
#include <stdexcept>
#include <cmath>



class Waveform {
public:
    // Constructors
    Waveform();
    Waveform(const std::vector<double>& samples, double dt = 1.0);


    std::vector<double>& GetMutableSamples(); // New method to get mutable reference to samples 

    enum class PulsePolarity { Positive, Negative, Unknown };

    struct PulsePeak { double amplitude; size_t index; };
    PulsePolarity GetPulsePolarity() const;
    PulsePeak GetPeak() const;

    // Basic access
    size_t Size() const;
    double GetSample(size_t i) const;
    double GetDt() const;
    void SetDt(double dt);
    void Scale(double factor);

    const std::vector<double>& GetSamples() const;
    void SetPulseWindow(size_t start, size_t end); // set analysis range (inclusive start, exclusive end)

    // Plotting and analysis methods can be added here:
    TGraph* MakeGraph(const char* name = "waveform") const; // Create a TGraph of the waveform
    double ComputeBaseline(size_t nSamples) const; // Compute baseline using first nSamples
    double ComputeBaselineRMS(size_t nSamples) const; // Compute RMS of baseline using first nSamples

    // new waveform with baseline subtracted
    Waveform SubtractBaseline(size_t nSamplesForBaseline) const; // Return a new waveform with baseline subtracted 
    double IntegratePulse(size_t nSamplesAroundPeak = 7) const; // Integrate pulse within defined pulse window
    double GetCFDTime(double fraction = 0.5) const; // Get Constant Fraction Discrimination time within pulse window

    // Waveform-level selection ("does this waveform contain a real pulse?")
    // Computes baseline RMS from the first nBaseline samples and checks if |peak| >= nSigma * RMS.
    // If usePulseWindow=true, peak finding uses the currently configured pulse window.
    bool HasSignalAboveNSigma(double nSigma, size_t nBaseline, bool usePulseWindow = true) const;

    // Simple statistics/helpers (useful for channel quality selection)
    double GetMean() const; // mean of all samples
    double GetMean(size_t start, size_t end) const; // mean over [start, end)
    size_t CountSamplesAbove(double threshold) const; // count samples > threshold across all samples
    size_t CountSamplesAbove(double threshold, size_t start, size_t end) const; // count over [start, end)

    // Convenience: count samples above a multiple of baseline RMS (baseline-subtracted waveforms recommended)
    size_t CountSamplesAboveNRMS(double nRMS, size_t nBaselineSamples) const;
    size_t CountSamplesAboveNRMS(double nRMS, size_t nBaselineSamples, size_t start, size_t end) const;

    // Best-channel bookkeeping (optional; -1 means unset)
    void SetBestChannel(int ch);
    int GetBestChannel() const;
    bool HasBestChannel() const;

private:
    std::vector<double> fSamples;  // ADC samples
    double fDt;                    // sampling interval

    size_t fPulseStart = 100; // start sample for analysis
    size_t fPulseEnd = 800;   // end sample for analysis, 0 means till end

    int fBestChannel = -1;
};

#endif
