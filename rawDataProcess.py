# Script: rawDataProcess.py
# Purpose: Process raw scan data from CAEN digitizer and generate CSV/ROOT files for further analysis
# Author: Andrew Cheyne
# Date: 2026-01-15

# Data output formats: CSV, ROOT
# Data input formats: Raw ASCII/binary files from CAEN digitizer with specific naming conventions

import numpy as np
import os
import re
import json
import argparse
import ROOT
from multiprocessing import Pool
import glob
from tqdm import tqdm


## set global constants (will be overridden by config file if provided)
WAVEFORM_LENGTH = 1024  # samples per waveform
WINDOW_START = 200     # start of integration window
WINDOW_END = 600       # end of integration window
V_RANGE = 1.0         # volts
ADC_BITS = 12         # bits
SAMPLE_RATE = 5e9     # samples per second
MCP_VOLTAGE = -2400  # volts
MAX_EVENTS_PER_FILE = 100  # max events to process per file (for testing)
OUTPUT_FILE = "laser_scanout.root"  # default output filename

DEFAULT_CONFIG = {
    "waveform_length": WAVEFORM_LENGTH,
    "window_start": WINDOW_START,
    "window_end": WINDOW_END,
    "v_range": V_RANGE,
    "adc_bits": ADC_BITS,
    "sample_rate": SAMPLE_RATE,
    "mcp_voltage": MCP_VOLTAGE,
    "max_events_per_file": MAX_EVENTS_PER_FILE,
    "output_file": OUTPUT_FILE,
}

def load_config(config_path):
    """Load configuration from JSON file with defaults."""
    config = DEFAULT_CONFIG.copy()
    if config_path and os.path.exists(config_path):
        with open(config_path, 'r') as f:
            user_config = json.load(f)
            config.update(user_config)
    return config

def apply_config(config):
    """Apply configuration values to global constants."""
    global WAVEFORM_LENGTH, WINDOW_START, WINDOW_END, V_RANGE, ADC_BITS
    global SAMPLE_RATE, MCP_VOLTAGE, MAX_EVENTS_PER_FILE, OUTPUT_FILE
    WAVEFORM_LENGTH = config.get("waveform_length", WAVEFORM_LENGTH)
    WINDOW_START = config.get("window_start", WINDOW_START)
    WINDOW_END = config.get("window_end", WINDOW_END)
    V_RANGE = config.get("v_range", V_RANGE)
    ADC_BITS = config.get("adc_bits", ADC_BITS)
    SAMPLE_RATE = config.get("sample_rate", SAMPLE_RATE)
    MCP_VOLTAGE = config.get("mcp_voltage", MCP_VOLTAGE)
    MAX_EVENTS_PER_FILE = config.get("max_events_per_file", MAX_EVENTS_PER_FILE)
    OUTPUT_FILE = config.get("output_file", OUTPUT_FILE)


def fixed_window_integral(waveform, window_size=15, mask_min=440, mask_max=497):
    """
    Calculate the integral of the waveform around its peak within a fixed window.
    """
    v_range = V_RANGE  # volts
    adc_bits = ADC_BITS  # bits
    sample_rate = SAMPLE_RATE  # samples per second

    peak_index = np.argmax(waveform[mask_min:mask_max]) + mask_min
    half_window = window_size // 2
    start_index = max(0, peak_index - half_window)
    end_index = min(len(waveform), peak_index + half_window)

    # Convert ADC counts to volts
    adc_to_volts = v_range / (2**adc_bits)
    waveform_volts = waveform * adc_to_volts

    time_per_sample = 1.0 / sample_rate  # seconds per sample

    # Integrate (trapezoidal rule)
    try :
        integral = np.trapezoid(waveform_volts[start_index:end_index], dx=time_per_sample)
    except Exception: 
        integral = np.trapz(waveform_volts[start_index:end_index], dx=time_per_sample) # old numpy versions
    return integral

def robust_baseline(waveform, percentile=10):
    """
    Calculate baseline using percentile method
    (robust against pulses in baseline region)
    
    Parameters:
    -----------
    percentile : float
        Percentile to use (lower percentile for negative pulses)
    """
    return np.percentile(waveform, percentile)

def polynomial_baseline(waveform, degree=3, exclude_pulse_region=None):
    """
    Fit polynomial baseline (for drifting baseline)
    
    Parameters:
    -----------
    degree : int
        Polynomial degree
    exclude_pulse_region : tuple
        (start, end) region to exclude from fit
    """
    samples = np.arange(len(waveform))
    
    # Mask out pulse region
    if exclude_pulse_region:
        mask = np.ones(len(waveform), dtype=bool)
        mask[exclude_pulse_region[0]:exclude_pulse_region[1]] = False
    else:
        mask = np.ones(len(waveform), dtype=bool)
    
    # Fit polynomial to non-pulse regions
    coeffs = np.polyfit(samples[mask], waveform[mask], degree)
    baseline = np.polyval(coeffs, samples)
    
    return waveform - baseline



def read_raw_file(
    file_path,
    record_length=1024,
    threshold=-6,
    coin_window=(0, 1000),
    keep_waveform=True,
    channel=0,
    laser_x=None,
    laser_y=None,
    voltage=None,
    file_id=0,
    max_events=MAX_EVENTS_PER_FILE,
):
    events = []
    current_waveform = []
    event_number = 0

    with open(file_path, "r") as f:
        for line in f:
            current_waveform.append(float(line.strip()))

            if len(current_waveform) < record_length:
                continue

            wf = np.array(current_waveform[:record_length]) # extract one waveform
            current_waveform = current_waveform[record_length:] # reset for next waveform

            baseline = np.mean(wf[:50])
            baseline_end = np.mean(wf[-50:])
            wf = wf - min(baseline, baseline_end)

            min_val = np.min(wf[coin_window[0]:coin_window[1]])
            min_arg = np.argmin(wf[coin_window[0]:coin_window[1]]) + coin_window[0]

            # timing information (simple peak time for now)
            peaktime = min_arg / SAMPLE_RATE  # in seconds

            integral = fixed_window_integral(wf, window_size=15, mask_min=440, mask_max=497)
            voltage = voltage if voltage is not None else MCP_VOLTAGE



            if min_val < threshold:
                ev = {
                    "file_id": file_id,
                    "event_number": event_number,
                    "channel": channel,
                    "laser_x": laser_x,
                    "laser_y": laser_y,
                    "integral": integral, # in V*s*50ohms
                    "min_value_adcu": float(min_val),
                    "min_value_mV": float(min_val * (V_RANGE / (2**ADC_BITS)) * 1000), # convert to mV
                    "peaktime_s": peaktime,
                }
                if keep_waveform:
                    ev["waveform"] = wf.astype(np.float32)
                events.append(ev)

            event_number += 1
            if max_events and event_number >= max_events:
                break

    return events



FILENAME_RE = re.compile(
    r"pos_(?P<x>\d+\.\d{2})_(?P<y>\d+\.\d{2})_Ch__(?P<ch>\d+)\.txt"
)

def process_single_file(args):
    filepath, file_id = args
    name = os.path.basename(filepath)

    match = FILENAME_RE.match(name)
    if not match:
        return []

    x = float(match.group("x"))
    y = float(match.group("y"))
    ch = int(match.group("ch"))

    return read_raw_file(
        filepath,
        channel=ch,
        laser_x=x,
        laser_y=y,
        file_id=file_id,
        threshold=-2,
        keep_waveform=True,
        max_events=5000,
    )

def write_root(events, output_path):
    f = ROOT.TFile(output_path, "RECREATE")
    t = ROOT.TTree("T", "MCP laser scan events")

    # Scalars
    file_id       = np.zeros(1, np.int32) # file identifier to track source file
    event_number  = np.zeros(1, np.int32) # event number within file
    channel       = np.zeros(1, np.int32) # channel number
    laser_x       = np.zeros(1, np.float32) # laser x position
    laser_y       = np.zeros(1, np.float32) # laser y position
    min_value_adcu     = np.zeros(1, np.float32) # minimum value in waveform (ADC units)
    min_value_mV     = np.zeros(1, np.float32) # minimum value in waveform (mV)
    integral    = np.zeros(1, np.float32) # integral of pulse (V*s)
    peaktime_s     = np.zeros(1, np.float32) # peak time in seconds

    waveform = ROOT.std.vector("float")()

    t.Branch("file_id", file_id, "file_id/I")
    t.Branch("event_number", event_number, "event_number/I")
    t.Branch("channel", channel, "channel/I")
    t.Branch("laser_x", laser_x, "laser_x/F")
    t.Branch("laser_y", laser_y, "laser_y/F")
    t.Branch("min_value_adcu", min_value_adcu, "min_value_adcu/F")
    t.Branch("min_value_mV", min_value_mV, "min_value_mV/F")
    t.Branch("integral", integral, "integral/F")
    t.Branch("peaktime_s", peaktime_s, "peaktime_s/F")
    t.Branch("waveform", waveform)

    for ev in events:
        file_id[0] = ev["file_id"]
        event_number[0] = ev["event_number"]
        channel[0] = ev["channel"]
        laser_x[0] = ev["laser_x"]
        laser_y[0] = ev["laser_y"]
        min_value_adcu[0] = ev["min_value_adcu"]
        min_value_mV[0] = ev["min_value_mV"]
        integral[0] = ev["integral"]
        peaktime_s[0] = ev["peaktime_s"]

        waveform.clear()
        for v in ev["waveform"]:
            waveform.push_back(v)

        t.Fill()

    t.Write()
    f.Close()


###################
## MAIN FUNCTION ##
###################

def main():
    parser = argparse.ArgumentParser(
        description="Process raw scan data from CAEN digitizer and generate CSV/ROOT files"
    )
    parser.add_argument(
        "--config",
        type=str,
        default=None,
        help="Path to JSON config file with paths and global constants"
    )
    parser.add_argument(
        "--data-path",
        type=str,
        default="/w/work5/home/nptest/MCP_scans/xmas-18-12-2025__12_35",
        help="Base path to scan data directory"
    )
    parser.add_argument(
        "--output",
        type=str,
        default=None,
        help="Output ROOT filename (overrides config)"
    )
    parser.add_argument(
        "--processes",
        type=int,
        default=8,
        help="Number of processes for multiprocessing pool"
    )
    
    args = parser.parse_args()
    
    # Load and apply configuration
    config = load_config(args.config)
    apply_config(config)
    
    base_path = args.data_path
    output_file = args.output if args.output else OUTPUT_FILE
    
    files = sorted(glob.glob(f"{base_path}/*.txt"))
    if not files:
        print(f"Error: No .txt files found in {base_path}")
        return
    
    tasks = list(zip(files, range(len(files))))

    all_events = []

    with Pool(processes=args.processes) as pool:
        for result in tqdm(pool.imap_unordered(process_single_file, tasks),
                           total=len(tasks)):
            all_events.extend(result)

    print(f"Processed a total of {len(all_events)} events from {len(files)} files.")
    print(f"Writing output ROOT file to {output_file}...")
    write_root(all_events, output_file)

if __name__ == "__main__":
    main()
