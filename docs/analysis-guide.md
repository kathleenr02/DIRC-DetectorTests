# Analysis Guide 📊

Comprehensive guide for analyzing MCP-PMT test data using Jupyter notebooks and analysis tools.

## Table of Contents
- [Overview](#overview)
- [Environment Setup](#environment-setup)
- [Notebook Structure](#notebook-structure)
- [LaserScan.ipynb Usage](#laserscannipynb-usage)
- [Photek_gaincurve.ipynb Usage](#photek_gaincurvipynb-usage)
- [Utility Functions](#utility-functions)
- [Plotting Utilities](#plotting-utilities)
- [Data Export Guidelines](#data-export-guidelines)
- [Troubleshooting](#troubleshooting)
- [Analysis Checklist](#analysis-checklist)

## Overview

This repository contains two main analysis notebooks for processing MCP-PMT detector test data:

| Notebook | Purpose | Input Data | Output |
|----------|---------|------------|--------|
| `LaserScan.ipynb` | Spatial response mapping | Position scan waveforms | 2D heatmaps, uniformity metrics |
| `Photek_gaincurve.ipynb` | Gain vs. voltage characterization | Waveforms at different HV | Gain curve, optimal voltage |

**Additional notebooks** in `/dev`:
- `MCP_analysis.ipynb` - Extended MCP analysis tools
- `fit_charge.ipynb` - Charge distribution fitting
- `fit_timing.ipynb` - Timing analysis
- Others - Development and specialized analyses

## Environment Setup

### Prerequisites

**Required**:
- Python 3.8 or later
- Jupyter Notebook or JupyterLab
- Git (for version control)

**Python packages**:
```bash
pip install numpy scipy matplotlib jupyter h5py pandas
```

Optional but recommended:
```bash
pip install seaborn tqdm ipywidgets
```

### Installation

1. **Clone repository** (if not already done):
   ```bash
   git clone <repository-url>
   cd DIRC-DetectorTests
   ```

2. **Set up Python environment**:
   
   Using venv:
   ```bash
   python -m venv venv
   source venv/bin/activate  # On Windows: venv\Scripts\activate
   pip install -r requirements.txt  # If requirements.txt exists
   ```
   
   Or using conda:
   ```bash
   conda create -n mcp-analysis python=3.10
   conda activate mcp-analysis
   pip install numpy scipy matplotlib jupyter h5py pandas
   ```

3. **Start Jupyter**:
   ```bash
   jupyter notebook
   # Or
   jupyter lab
   ```

4. **Open notebooks**:
   - Navigate to `LaserScan.ipynb` or `Photek_gaincurve.ipynb`
   - Run cells to verify installation

### Directory Structure

```
DIRC-DetectorTests/
├── LaserScan.ipynb              # Spatial scan analysis
├── Photek_gaincurve.ipynb       # Gain curve analysis
├── dev/                          # Development notebooks
│   ├── MCP_analysis.ipynb
│   ├── fit_charge.ipynb
│   └── ...
├── data/                         # Test data (organize by date/test)
│   └── YYYY-MM-DD_TestName/
│       ├── raw/
│       └── processed/
└── docs/                         # Documentation
```

## Notebook Structure

### Standard Notebook Template

Good analysis notebooks follow this structure:

```python
# Cell 1: Title and Description
"""
# [Notebook Title]

**Purpose**: Brief description of what this notebook does

**Input**: Description of required input data
**Output**: Description of generated output

**Author**: [Name]
**Date**: YYYY-MM-DD
**Last Modified**: YYYY-MM-DD
"""

# Cell 2: Imports
import numpy as np
import matplotlib.pyplot as plt
from scipy import signal, optimize
import os
import glob

# Cell 3: Configuration
# Set parameters here for easy modification
DATA_DIR = "data/2026-01-15_MCP-A_PositionScan/raw/"
OUTPUT_DIR = "data/2026-01-15_MCP-A_PositionScan/processed/"
PLOT_SETTINGS = {
    'dpi': 150,
    'figsize': (10, 8),
    'cmap': 'viridis'
}

# Cell 4: Helper Functions
def load_waveform(filename):
    """Load single waveform from file"""
    # Implementation
    pass

def process_waveform(waveform):
    """Process waveform (baseline, integration, etc.)"""
    # Implementation
    pass

# Cell 5+: Analysis Steps
# Break analysis into logical cells:
# - Load data
# - Process data
# - Visualize results
# - Export results

# Final Cell: Summary
# Print summary statistics and key results
```

### Best Practices

**Code organization**:
- One logical operation per cell
- Use descriptive variable names
- Add comments for complex operations
- Use functions for repeated operations

**Documentation**:
- Markdown cells to explain each step
- Comments in code cells for clarity
- Include units in variable names when applicable
- Document assumptions and parameters

**Reproducibility**:
- Set random seeds if using random processes
- Use relative paths (not absolute)
- Include package versions in comments
- Save configuration in dedicated cell

## LaserScan.ipynb Usage

**Purpose**: Process position scan data to create spatial response maps of the MCP-PMT detector.

### Overview

This notebook:
1. Loads waveforms from each (X, Y) position
2. Processes waveforms (baseline correction, integration)
3. Calculates response metrics (charge, amplitude, timing)
4. Creates 2D heatmaps showing spatial distribution
5. Exports results for further analysis

### Configuration

**First cell** - Set these parameters:

```python
# Data configuration
DATA_BASE_DIR = "data/2026-01-15_MCP-A_PositionScan/raw/"
OUTPUT_DIR = "data/2026-01-15_MCP-A_PositionScan/processed/"

# Scan parameters (should match test settings)
X_POSITIONS = np.arange(0, 50, 2)  # X positions in mm
Y_POSITIONS = np.arange(0, 50, 2)  # Y positions in mm

# Waveform processing parameters
BASELINE_WINDOW = (0, 100)      # Samples for baseline calculation
INTEGRATION_WINDOW = (120, 180)  # Samples for charge integration
AMPLITUDE_METHOD = 'min'         # 'min' or 'max' depending on polarity

# Plotting parameters
COLORMAP = 'viridis'
DPI = 150
```

### Loading Data

The notebook loads waveforms from position-labeled directories:

```python
def load_position_data(x, y, base_dir):
    """
    Load all waveforms from a specific position
    
    Parameters:
    -----------
    x, y : float
        Position coordinates
    base_dir : str
        Base directory containing position subdirectories
    
    Returns:
    --------
    waveforms : array
        Array of waveforms (n_events, n_samples)
    """
    pos_dir = os.path.join(base_dir, f"pos_{x:.1f}_{y:.1f}")
    files = glob.glob(os.path.join(pos_dir, "wave_*.dat"))
    
    waveforms = []
    for f in files:
        wf = np.loadtxt(f)  # Adjust based on actual format
        waveforms.append(wf)
    
    return np.array(waveforms)
```

**Data format notes**:
- Waveforms stored as binary or ASCII files
- One file per event (or all events in one file)
- Format depends on CAEN digitizer output
- May need to adjust loading function for your data

### Processing Waveforms

**Baseline correction**:
```python
def baseline_correct(waveform, baseline_window=(0, 100)):
    """
    Subtract baseline from waveform
    
    Parameters:
    -----------
    waveform : array
        Raw waveform samples
    baseline_window : tuple
        (start, end) sample indices for baseline calculation
    
    Returns:
    --------
    corrected : array
        Baseline-corrected waveform
    """
    baseline = np.mean(waveform[baseline_window[0]:baseline_window[1]])
    return waveform - baseline
```

**Charge integration**:
```python
def integrate_pulse(waveform, integration_window, dt=1.0):
    """
    Integrate pulse to calculate total charge
    
    Parameters:
    -----------
    waveform : array
        Baseline-corrected waveform
    integration_window : tuple
        (start, end) sample indices for integration
    dt : float
        Time step between samples (ns)
    
    Returns:
    --------
    charge : float
        Integrated charge (ADC counts × ns, or converted to pC)
    """
    pulse = waveform[integration_window[0]:integration_window[1]]
    charge = np.sum(np.abs(pulse)) * dt
    return charge
```

**Peak finding**:
```python
def find_peak_amplitude(waveform):
    """
    Find peak amplitude in waveform
    
    Returns:
    --------
    amplitude : float
        Peak amplitude (ADC counts)
    time : float
        Time of peak (sample index)
    """
    idx = np.argmin(waveform)  # Or argmax for positive pulses
    amplitude = waveform[idx]
    return amplitude, idx
```

### Visualization

**2D heatmap**:
```python
def plot_heatmap(x_pos, y_pos, values, title="", output_file=None):
    """
    Create 2D heatmap of response
    
    Parameters:
    -----------
    x_pos, y_pos : array
        Position arrays
    values : 2D array
        Response values at each position
    title : str
        Plot title
    output_file : str
        If provided, save plot to this file
    """
    plt.figure(figsize=(10, 8))
    plt.pcolormesh(x_pos, y_pos, values.T, cmap='viridis', shading='auto')
    plt.colorbar(label='Response (a.u.)')
    plt.xlabel('X Position (mm)')
    plt.ylabel('Y Position (mm)')
    plt.title(title)
    plt.axis('equal')
    
    if output_file:
        plt.savefig(output_file, dpi=150, bbox_inches='tight')
    plt.show()
```

### Metrics Calculation

**Uniformity**:
```python
def calculate_uniformity(response_map):
    """
    Calculate uniformity metric
    
    Returns:
    --------
    uniformity : float
        Standard deviation / mean (lower is more uniform)
    """
    return np.std(response_map) / np.mean(response_map)
```

**Dead spot detection**:
```python
def find_dead_spots(response_map, threshold=0.1):
    """
    Identify positions with low response
    
    Parameters:
    -----------
    threshold : float
        Fraction of median below which position is "dead"
    
    Returns:
    --------
    dead_mask : bool array
        True where response is below threshold
    """
    median_response = np.median(response_map)
    dead_mask = response_map < (threshold * median_response)
    return dead_mask
```

### Export Results

```python
# Export processed data
import h5py

with h5py.File(os.path.join(OUTPUT_DIR, 'scan_results.hdf5'), 'w') as f:
    f.create_dataset('x_positions', data=X_POSITIONS)
    f.create_dataset('y_positions', data=Y_POSITIONS)
    f.create_dataset('charge_map', data=charge_map)
    f.create_dataset('amplitude_map', data=amplitude_map)
    f.attrs['detector'] = 'MCP-A'
    f.attrs['HV_setting'] = 1800
    f.attrs['date'] = '2026-01-15'

# Or export as CSV
np.savetxt(os.path.join(OUTPUT_DIR, 'charge_map.csv'), 
           charge_map, delimiter=',')
```

## Photek_gaincurve.ipynb Usage

**Purpose**: Analyze gain vs. high voltage to characterize MCP-PMT gain and find optimal operating voltage.

### Overview

This notebook:
1. Loads waveforms collected at different HV settings
2. Calculates average charge/amplitude for each voltage
3. Fits gain curve to exponential model
4. Extracts gain parameters
5. Recommends optimal operating voltage

### Gain Curve Formula

The MCP-PMT gain follows an exponential relationship with voltage:

```
G(V) = G₀ × exp((V - V₀) / V_char)
```

Where:
- `G(V)` = Gain at voltage V
- `G₀` = Pre-exponential factor (gain at V₀)
- `V₀` = Reference voltage (offset)
- `V_char` = Characteristic voltage (gain e-folding length)

**Typical values**:
- `V_char` ≈ 100-200 V (depends on MCP design)
- Gain range: 10³ - 10⁶

### Configuration

```python
# Data configuration
DATA_DIRS = {
    800: "data/gaincurve/HV_800V/",
    900: "data/gaincurve/HV_900V/",
    1000: "data/gaincurve/HV_1000V/",
    # ... more voltages
}

# Analysis parameters
BASELINE_WINDOW = (0, 100)
INTEGRATION_WINDOW = (120, 180)

# Fitting parameters
FIT_METHOD = 'exponential'  # or 'log-linear'
```

### Data Processing

For each voltage:
```python
def process_voltage_point(voltage, data_dir):
    """
    Process all waveforms at a given voltage
    
    Returns:
    --------
    mean_charge : float
        Mean integrated charge
    std_charge : float
        Standard deviation of charge
    """
    waveforms = load_all_waveforms(data_dir)
    charges = []
    
    for wf in waveforms:
        wf_corrected = baseline_correct(wf)
        charge = integrate_pulse(wf_corrected)
        charges.append(charge)
    
    return np.mean(charges), np.std(charges)
```

### Fitting the Gain Curve

**Exponential fit**:
```python
from scipy.optimize import curve_fit

def gain_model(V, G0, V0, Vchar):
    """Exponential gain model"""
    return G0 * np.exp((V - V0) / Vchar)

# Fit the data
voltages = np.array(list(DATA_DIRS.keys()))
charges = np.array([process_voltage_point(v, d) for v, d in DATA_DIRS.items()])

# Initial guess for parameters
p0 = [charges[0], voltages[0], 150]  # [G0, V0, Vchar]

# Perform fit
popt, pcov = curve_fit(gain_model, voltages, charges, p0=p0)
G0_fit, V0_fit, Vchar_fit = popt

print(f"Fitted parameters:")
print(f"  G₀ = {G0_fit:.2e}")
print(f"  V₀ = {V0_fit:.1f} V")
print(f"  V_char = {Vchar_fit:.1f} V")
```

**Log-linear fit** (alternative):
```python
# Take log of charge
log_charge = np.log(charges)

# Linear fit: ln(G) = ln(G0) + (V - V0) / Vchar
coeffs = np.polyfit(voltages, log_charge, 1)
slope = coeffs[0]
intercept = coeffs[1]

Vchar_fit = 1 / slope
# ... extract other parameters
```

### Interpretation

**Optimal operating voltage**:
- Typically chosen where gain is 10⁵ - 10⁶
- Before saturation region
- Good signal-to-noise ratio
- Stable operation

```python
def find_optimal_voltage(gain_function, target_gain=1e5):
    """
    Find voltage for target gain
    
    Returns:
    --------
    V_opt : float
        Voltage for target gain
    """
    from scipy.optimize import fsolve
    
    # Solve: gain_function(V) = target_gain
    V_opt = fsolve(lambda V: gain_function(V) - target_gain, 1500)[0]
    return V_opt

V_optimal = find_optimal_voltage(
    lambda V: gain_model(V, G0_fit, V0_fit, Vchar_fit),
    target_gain=1e5
)
print(f"Optimal voltage for gain 10⁵: {V_optimal:.0f} V")
```

### Visualization

```python
# Plot gain curve with fit
plt.figure(figsize=(10, 6))

# Data points
plt.errorbar(voltages, charges, yerr=charge_errors, 
             fmt='o', label='Data', capsize=5)

# Fitted curve
V_fit = np.linspace(voltages.min(), voltages.max(), 100)
G_fit = gain_model(V_fit, G0_fit, V0_fit, Vchar_fit)
plt.plot(V_fit, G_fit, 'r-', label='Fit')

# Optimal point
plt.axvline(V_optimal, color='g', linestyle='--', 
            label=f'Optimal: {V_optimal:.0f} V')

plt.xlabel('Voltage (V)')
plt.ylabel('Gain (a.u.)')
plt.yscale('log')
plt.legend()
plt.grid(True, alpha=0.3)
plt.title('MCP-PMT Gain vs. Voltage')
plt.savefig('gain_curve.png', dpi=150, bbox_inches='tight')
plt.show()
```

## Utility Functions

Common utility functions used across notebooks:

### Waveform Processing

```python
def smooth_waveform(waveform, window=5):
    """
    Apply moving average smoothing
    
    Parameters:
    -----------
    window : int
        Window size for moving average
    """
    from scipy.ndimage import uniform_filter1d
    return uniform_filter1d(waveform, size=window)

def find_pulses(waveform, threshold, min_separation=10):
    """
    Find all pulses above threshold
    
    Parameters:
    -----------
    threshold : float
        Threshold for pulse detection
    min_separation : int
        Minimum samples between pulses
    
    Returns:
    --------
    pulse_times : array
        Sample indices of detected pulses
    """
    from scipy.signal import find_peaks
    peaks, _ = find_peaks(-waveform, height=-threshold, 
                          distance=min_separation)
    return peaks
```

### Baseline Correction

```python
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
```

### Pulse Integration

```python
def trapezoidal_integration(waveform, window, dt=1.0):
    """
    Integrate using trapezoidal rule
    
    More accurate than rectangular integration
    """
    pulse = waveform[window[0]:window[1]]
    return np.trapz(np.abs(pulse), dx=dt)

def adaptive_integration(waveform, threshold_fraction=0.1):
    """
    Automatically determine integration window
    
    Parameters:
    -----------
    threshold_fraction : float
        Fraction of peak amplitude to define pulse edges
    """
    peak_idx = np.argmin(waveform)
    peak_amp = waveform[peak_idx]
    threshold = peak_amp * threshold_fraction
    
    # Find pulse start (before peak)
    start = peak_idx
    while start > 0 and waveform[start] < threshold:
        start -= 1
    
    # Find pulse end (after peak)
    end = peak_idx
    while end < len(waveform) - 1 and waveform[end] < threshold:
        end += 1
    
    return (start, end)
```

## Plotting Utilities

### Standard Plot Styling

```python
# Set matplotlib defaults
plt.rcParams['figure.dpi'] = 150
plt.rcParams['font.size'] = 12
plt.rcParams['axes.labelsize'] = 14
plt.rcParams['axes.titlesize'] = 16
plt.rcParams['legend.fontsize'] = 11
plt.rcParams['figure.figsize'] = (10, 6)

def apply_plot_style():
    """Apply consistent plot styling"""
    plt.style.use('seaborn-v0_8-darkgrid')  # or your preferred style
    # Custom adjustments
```

### Multi-panel Plots

```python
def plot_waveform_analysis(waveform, baseline_window, integration_window):
    """
    Create multi-panel plot showing waveform analysis steps
    """
    fig, axes = plt.subplots(2, 2, figsize=(14, 10))
    
    # Raw waveform
    axes[0, 0].plot(waveform)
    axes[0, 0].set_title('Raw Waveform')
    axes[0, 0].set_xlabel('Sample')
    axes[0, 0].set_ylabel('ADC Counts')
    
    # Baseline-corrected
    corrected = baseline_correct(waveform, baseline_window)
    axes[0, 1].plot(corrected)
    axes[0, 1].axhline(0, color='r', linestyle='--', alpha=0.5)
    axes[0, 1].set_title('Baseline Corrected')
    
    # Integration window highlighted
    axes[1, 0].plot(corrected)
    axes[1, 0].axvspan(integration_window[0], integration_window[1], 
                       alpha=0.3, color='yellow', label='Integration')
    axes[1, 0].legend()
    axes[1, 0].set_title('Integration Window')
    
    # Charge distribution (if multiple events)
    # axes[1, 1] - histogram or other analysis
    
    plt.tight_layout()
    return fig
```

## Data Export Guidelines

### HDF5 Export (Recommended for large datasets)

```python
import h5py

def export_to_hdf5(filename, data_dict, metadata=None):
    """
    Export data to HDF5 file
    
    Parameters:
    -----------
    filename : str
        Output file path
    data_dict : dict
        Dictionary of datasets {name: array}
    metadata : dict
        Dictionary of metadata attributes
    """
    with h5py.File(filename, 'w') as f:
        # Save datasets
        for name, data in data_dict.items():
            f.create_dataset(name, data=data, compression='gzip')
        
        # Save metadata as attributes
        if metadata:
            for key, value in metadata.items():
                f.attrs[key] = value

# Example usage
export_to_hdf5(
    'scan_results.hdf5',
    {
        'x_positions': x_pos,
        'y_positions': y_pos,
        'charge_map': charge_map,
        'amplitude_map': amp_map
    },
    metadata={
        'detector': 'MCP-A',
        'date': '2026-01-15',
        'HV': 1800,
        'operator': 'Name'
    }
)
```

### Plot Export

```python
def save_plot(fig, basename, formats=['png', 'pdf']):
    """
    Save plot in multiple formats
    
    Parameters:
    -----------
    fig : matplotlib figure
        Figure to save
    basename : str
        Base filename (without extension)
    formats : list
        List of formats to save
    """
    for fmt in formats:
        filename = f"{basename}.{fmt}"
        fig.savefig(filename, dpi=300 if fmt == 'png' else None,
                   bbox_inches='tight')
        print(f"Saved: {filename}")
```

### CSV Export

```python
def export_results_csv(filename, x, y, values):
    """
    Export 2D scan results to CSV
    
    Format: X, Y, Value
    """
    import pandas as pd
    
    # Create mesh grid
    X, Y = np.meshgrid(x, y)
    
    # Flatten and combine
    df = pd.DataFrame({
        'X_mm': X.flatten(),
        'Y_mm': Y.flatten(),
        'Response': values.T.flatten()
    })
    
    df.to_csv(filename, index=False)
    print(f"Exported to {filename}")
```

## Troubleshooting

### Common Issues

**Issue**: "File not found" errors
- **Cause**: Incorrect path or file naming
- **Solution**: Check DATA_DIR path, verify file naming convention matches

**Issue**: "Out of memory" when loading large datasets
- **Cause**: Loading all waveforms at once
- **Solution**: Process in batches, use generators, or downsample

**Issue**: Baseline correction doesn't work well
- **Cause**: Pulse in baseline window, drifting baseline
- **Solution**: Adjust baseline window, use robust/polynomial baseline

**Issue**: Integration gives wrong results
- **Cause**: Wrong polarity, wrong window, noise
- **Solution**: Check pulse polarity, adjust window, smooth waveform first

**Issue**: Fit doesn't converge
- **Cause**: Bad initial guess, wrong model, noisy data
- **Solution**: Adjust p0 initial parameters, try log-linear fit, filter outliers

**Issue**: Plots don't display
- **Cause**: Matplotlib backend issue
- **Solution**: Add `%matplotlib inline` (Jupyter), check backend settings

### Data Quality Checks

```python
def check_data_quality(waveform):
    """
    Quick quality checks on waveform
    
    Returns:
    --------
    issues : list
        List of detected issues
    """
    issues = []
    
    # Check for saturation
    if np.max(np.abs(waveform)) > 4000:  # Assuming 12-bit ADC
        issues.append("Possible saturation")
    
    # Check for excessive noise
    if np.std(waveform[:100]) > 50:  # Baseline noise
        issues.append("High baseline noise")
    
    # Check for zero/constant signal
    if np.std(waveform) < 1:
        issues.append("No signal variation")
    
    return issues
```

## Analysis Checklist

Use this checklist for systematic analysis:

### Data Loading
- [ ] Verify data directory path is correct
- [ ] Check that all expected files are present
- [ ] Confirm data format matches loading function
- [ ] Test load one file before processing all

### Processing
- [ ] Choose appropriate baseline correction method
- [ ] Verify baseline window doesn't include pulse
- [ ] Check integration window captures full pulse
- [ ] Validate pulse polarity (positive/negative)
- [ ] Apply quality cuts to remove bad events

### Visualization
- [ ] Choose appropriate color scale
- [ ] Add axis labels with units
- [ ] Include title with key information
- [ ] Add colorbar/legend where needed
- [ ] Save plots in both PNG (web) and PDF (print)

### Export
- [ ] Save processed data (HDF5 or CSV)
- [ ] Include metadata (detector, HV, date, etc.)
- [ ] Export key plots
- [ ] Create summary README with results

### Documentation
- [ ] Note any data quality issues
- [ ] Record analysis parameters used
- [ ] Document any manual cuts or adjustments
- [ ] Save notebook with outputs for reference

### Validation
- [ ] Results make physical sense?
- [ ] Consistent with previous measurements?
- [ ] Error estimates reasonable?
- [ ] Cross-check with alternative methods?

---

*Last Updated: 2026-01-15*
