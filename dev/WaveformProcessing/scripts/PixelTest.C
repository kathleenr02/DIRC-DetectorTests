// PixelTest.C
// Small scratchpad macro for testing waveform quality / best-channel logic.
//
// Run from ROOT (example):
//   root -l -b -q 'scripts/PixelTest.C("/path/to/file.txt")'
//
// This macro uses the streaming counter in WaveformIO to count how many
// waveforms in a text file contain a "real" pulse: |peak| >= nSigma * baselineRMS.

#include "../Waveform.h"
#include "../WaveformIO.h"

#include <iostream>
#include <string>
#include <cstdio>
#include <map>

#include "TSystemDirectory.h"
#include "TList.h"
#include "TSystemFile.h"
#include "TString.h"
#include "TH2D.h"
#include "TCanvas.h"
#include "TFile.h"


void PixelTest(double x = 108.0, double y = 85.0, double nSigma = 5.0) {
	// Keep defaults aligned with other macros (e.g. BestChannelMapTree.C)
	const double fDt = 1.0 / 5e9;
	const float ADC_LSB = 1.0f / 4096.0f;

	const size_t samplesPerWaveform = 1024;
	const size_t nBaseline = 50;
	const size_t pulseWindowStart = 100;
	const size_t pulseWindowEnd = 800;
	const size_t nWaveformsMax = 0; // 0 = no limit

	int bestCh = -1;
	size_t bestPassed = 0;

	for (int ch = 0; ch <= 31; ++ch) {
		char fname[512];
		sprintf(fname,
				"/w/work5/home/nptest/MCP_scans/Photek_1mm-11-12-2025__09_31/pos_%.2f_%.2f_Ch__%d.txt",
				x, y, ch);

		const size_t nPassed = CountWaveformsAboveNSigmaInFile(
			fname,
			nSigma,
			nBaseline,
			samplesPerWaveform,
			fDt,
			/*subtractBaseline=*/true,
			/*usePulseWindow=*/true,
			pulseWindowStart,
			pulseWindowEnd,
			ADC_LSB,
			nWaveformsMax
		);

		std::cout << "Ch " << ch << ": " << nPassed << " waveforms passed" <<  " of " << nWaveformsMax << std::endl;

		if (nPassed > bestPassed) {
			bestPassed = nPassed;
			bestCh = ch;
		}
	}

	std::cout << "Pixel (" << x << "," << y << ") best channel = " << bestCh
			  << " (" << bestPassed << " waveforms passed, nSigma=" << nSigma << ")" << std::endl;
}


// Scan a directory, parse filenames like: pos_%.2f_%.2f_Ch__%d.txt
// For each (x,y), determine which channel has the largest number of passing waveforms.
// Then fill a TH2D heatmap with bin content = best channel.
void PixelTest_ScanDir(const char* scanDir = "/w/work5/home/nptest/MCP_scans/Photek_1mm-11-12-2025__09_31",
					   double nSigma = 5.0,
					   const char* outRootFile = "BestChannelMap_pixeltest.root") {
	// Threshold/counter settings
	const double fDt = 1.0 / 5e9;
	const float ADC_LSB = 1.0f / 4096.0f;

	const size_t samplesPerWaveform = 1024;
	const size_t nBaseline = 50;
	const size_t pulseWindowStart = 100;
	const size_t pulseWindowEnd = 800;
	const size_t nWaveformsMax = 0; // 0 = no limit

	struct BestInfo {
		size_t nPassed = 0;
		int bestCh = -1;
	};

	// key = (x*100 rounded, y*100 rounded) so we don't fight float map ordering
	using Key = std::pair<int,int>;
	std::map<Key, BestInfo> best;

	double minX =  1e9, maxX = -1e9;
	double minY =  1e9, maxY = -1e9;

	TSystemDirectory dir("scanDir", scanDir);
	TList* files = dir.GetListOfFiles();
	if (!files) {
		std::cerr << "PixelTest_ScanDir: could not list directory: " << scanDir << std::endl;
		return;
	}

	size_t nFilesConsidered = 0;
	size_t nFilesParsed = 0;

	TIter next(files);
	while (auto* obj = next()) {
		auto* f = dynamic_cast<TSystemFile*>(obj);
		if (!f) continue;
		if (f->IsDirectory()) continue;

		const TString name = f->GetName();
		if (!name.EndsWith(".txt")) continue;
		if (!name.BeginsWith("pos_")) continue;

		++nFilesConsidered;

		double x = 0.0, y = 0.0;
		int ch = -1;
		// ROOT's sscanf wrapper returns number of items matched
		if (sscanf(name.Data(), "pos_%lf_%lf_Ch__%d.txt", &x, &y, &ch) != 3) {
			continue;
		}
		if (ch < 0 || ch > 31) continue;

		++nFilesParsed;

		char fullpath[1024];
		snprintf(fullpath, sizeof(fullpath), "%s/%s", scanDir, name.Data());

		const size_t nPassed = CountWaveformsAboveNSigmaInFile(
			std::string(fullpath),
			nSigma,
			nBaseline,
			samplesPerWaveform,
			fDt,
			/*subtractBaseline=*/true,
			/*usePulseWindow=*/true,
			pulseWindowStart,
			pulseWindowEnd,
			ADC_LSB,
			nWaveformsMax
		);

		const int xi = static_cast<int>(std::lround(x * 100.0));
		const int yi = static_cast<int>(std::lround(y * 100.0));
		Key key{xi, yi};

		auto& bi = best[key];
		if (nPassed > bi.nPassed) {
			bi.nPassed = nPassed;
			bi.bestCh = ch;
		}

		if (x < minX) minX = x;
		if (x > maxX) maxX = x;
		if (y < minY) minY = y;
		if (y > maxY) maxY = y;
	}

	std::cout << "PixelTest_ScanDir: considered " << nFilesConsidered
			  << " .txt files, parsed " << nFilesParsed
			  << ", unique pixels " << best.size() << std::endl;

	if (best.empty()) {
		std::cerr << "PixelTest_ScanDir: no matching files found in: " << scanDir << std::endl;
		return;
	}

	// Create a simple binning that matches your 0.01 precision in filenames.
	// Add half-bin padding to include edges nicely.
	const double step = 1.0; // assume 1mm spacing in scan; adjust if needed
	const int nBinsX = static_cast<int>(std::floor((maxX - minX) / step + 0.5)) + 1;
	const int nBinsY = static_cast<int>(std::floor((maxY - minY) / step + 0.5)) + 1;

	TH2D* hBest = new TH2D(
		"hBest",
		Form("Best Channel Map;X;Y (nSigma=%.2f)", nSigma),
		nBinsX, minX - 0.5*step, minX - 0.5*step + nBinsX*step,
		nBinsY, minY - 0.5*step, minY - 0.5*step + nBinsY*step
	);

	for (const auto& kv : best) {
		const double x = kv.first.first / 100.0;
		const double y = kv.first.second / 100.0;
		const int ch = kv.second.bestCh;
		hBest->Fill(x, y, ch);
	}

	// Output ROOT file
	TFile* out = new TFile(outRootFile, "RECREATE");
	hBest->Write();
	out->Close();
	delete out;

	// Quick draw
	TCanvas* c = new TCanvas("cBest_pixeltest", "Best Channel Map", 900, 700);
	hBest->SetStats(false);
	hBest->Draw("COLZ TEXT");
	c->Update();

	std::cout << "Wrote: " << outRootFile << std::endl;
}

