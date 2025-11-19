import os
import re
import numpy as np
import pandas as pd
import matplotlib.pyplot as plt
from collections import defaultdict
from scipy.signal import find_peaks
from scipy.ndimage import gaussian_filter1d
from multiprocessing import Pool, cpu_count
import matplotlib.gridspec as gridspec


# ----------------------------
# USER PARAMETERS
# ----------------------------
# base_dir = "/scratch2/data/Photek-12-11-2025__13_13"
base_dir = "/scratch2/data/Photek-14-11-2025__15_40" # CHANGE THIS to your data folder *will also make an output folder with this name*

max_events = int(1e3)     # limit per channel
min_total_peaks = 5      # minimum signals required to consider a channel
n_waveforms = 100         # number of waveforms to overlay per channel
top_k = 3                 # top channels to show in overlay
slice_start, slice_stop = 350, 600 # sample range for peak search

# Fixed grid bounds for heatmap
x_grid = np.arange(80, 80+64 + 2, 2)  # 80, 82, ..., 140
y_grid = np.arange(87, 87+32 + 2, 2)

# ----------------------------
# HELPER FUNCTIONS
# ----------------------------

def load_waveforms_caen(path, max_events=None):
    """
    Parse CAEN waveform file.
    Handles first line of each event starting with ##########.
    Returns numpy array of shape (n_events, 1024)
    """
    with open(path, "r") as f:
        lines = f.read().splitlines()

    wfs = []
    i = 0
    L = len(lines)

    while i < L:
        line = lines[i]
        if line.startswith("#Record Length"):
            try:
                record_len = int(line.split(":")[1].strip())
            except:
                record_len = 1024

            # Skip metadata to line starting with ########
            i += 1
            while i < L and not lines[i].startswith("########"):
                i += 1
            if i >= L:
                break

            # First sample
            first_sample_line = lines[i]
            first_sample = float(first_sample_line.lstrip("#"))

            # Next 1023 samples
            i += 1
            start = i
            end = i + (record_len - 1)
            if end > L:
                break

            try:
                rest_samples = np.array(lines[start:end], dtype=float)
                wf = np.concatenate([[first_sample], rest_samples])
                wfs.append(wf)
            except:
                pass

            i = end
            if max_events and len(wfs) >= max_events:
                break
        else:
            i += 1

    if len(wfs) == 0:
        return np.empty((0, 1024))
    return np.vstack(wfs)


def process_channel(args):
    """
    Process a single channel file: load waveforms, baseline subtract,
    find peaks, return summary info.
    """
    x, y, ch, fpath = args
    wfs = load_waveforms_caen(fpath, max_events=max_events)
    if wfs.shape[0] == 0:
        return None

    # baseline subtract
    wfs = wfs - wfs[:, :10].mean(axis=1, keepdims=True)

    # slice for peak search
    wfs_slice = -wfs[:, slice_start:slice_stop]   # invert for minima
    wfs_slice_sm = gaussian_filter1d(wfs_slice, sigma=2, axis=1)

    n_events = wfs.shape[0]
    n_peaks_list = []
    peak_indices_list = []
    peak_heights_list = []

    for evt in range(n_events):
        peaks, props = find_peaks(
            wfs_slice_sm[evt],
            prominence=10,
            distance=20,
            height=5
        )
        global_peaks = peaks + slice_start
        n_peaks_list.append(len(global_peaks))
        peak_indices_list.append(global_peaks)
        peak_heights_list.append(props.get('peak_heights'))

    total_peaks = sum(n_peaks_list)

    return {
        'x': x,
        'y': y,
        'ch': ch,
        'wfs': wfs,
        'n_peaks_list': n_peaks_list,
        'peak_indices_list': peak_indices_list,
        'peak_heights_list': peak_heights_list,
        'total_peaks': total_peaks
    }

# ----------------------------
# DISCOVER FILES
# ----------------------------
pattern = re.compile(r"pos_(\d+)\.00_(\d+)\.00_Ch__(\d+)\.txt")
grouped_positions = defaultdict(list)

for fname in os.listdir(base_dir):
    match = pattern.match(fname)
    if match:
        x, y, ch = map(int, match.groups())
        grouped_positions[(x, y)].append(ch)

print(f"Found {len(grouped_positions)} positions with data.")

# ----------------------------
# PROCESS ALL POSITIONS
# ----------------------------
heatmap = {}

# take the end of base_dir as output folder name
out_name = os.path.basename(base_dir.rstrip("/"))
out_folder = f"/home/nptest/MCP_Scan/lasermap2_output/{out_name}"
os.makedirs(out_folder, exist_ok=True)
os.chdir(out_folder)
print(f"Output folder: {out_folder}")

def process_position(pos):
    x, y = pos
    channels = grouped_positions[pos]
    args_list = [(x, y, ch, os.path.join(base_dir, f"pos_{x}.00_{y}.00_Ch__{ch}.txt")) for ch in channels]

    results = []
    for r in args_list:
        res = process_channel(r)
        if res and res['total_peaks'] >= min_total_peaks:
            results.append(res)

    if len(results) == 0:
        return None

    results.sort(key=lambda r: r['total_peaks'], reverse=True)
    top_channels = results[:top_k]

    # ----------------------------
    # PLOT SUMMARY
    # ----------------------------


    fig = plt.figure(figsize=(20, 4 * top_k))
    fig.suptitle(f"Laser position x={x}, y={y}")

    gs = gridspec.GridSpec(top_k, 2, width_ratios=[1, 2])

    # Histogram spans all rows in the first column
    ax_hist = fig.add_subplot(gs[:, 0])
    ch_labels = [r['ch'] for r in results]
    totals = [r['total_peaks'] for r in results]
    ax_hist.bar(ch_labels, totals, width=0.8)
    ax_hist.set_xticks(range(32))
    ax_hist.set_xlabel("Channel")
    ax_hist.set_ylabel("Total signals")
    ax_hist.set_title("Total signals per channel")

    # Right column: one subplot per top channel waveform
    for i, r in enumerate(top_channels):
        ax_wf = fig.add_subplot(gs[i, 1])
        wfs_plot = r['wfs'][:n_waveforms]
        for wf in wfs_plot:
            ax_wf.plot(wf, alpha=0.3)
        ax_wf.set_title(f"Channel {r['ch']} waveforms")
        ax_wf.set_xlabel("Sample")
        ax_wf.set_ylabel("Amplitude")

    plt.tight_layout(rect=[0, 0, 1, 0.96])
    plt.savefig(f"summary_pos_{x}_{y}.png")
    plt.close(fig)



    if len(top_channels) > 0:
        top_ch = top_channels[0]['ch']
        top_total_peaks = top_channels[0]['total_peaks']
        return (x, y, top_ch, top_total_peaks)
    else:
        return None


# ----------------------------
# MULTIPROCESSING
# ----------------------------
from tqdm import tqdm

positions = list(grouped_positions.keys())

heatmap = {}


with Pool(processes=cpu_count()) as pool:
    for res in tqdm(pool.imap_unordered(process_position, positions), total=len(positions)):
        if res:
            x, y, ch, total_peaks = res
            if total_peaks >= min_total_peaks:   # only positions with enough signals
                heatmap[(x, y)] = (ch, total_peaks)


# ----------------------------
# 2D HEATMAP
# ----------------------------
# Fixed grid bounds


signal_grid = np.zeros((len(y_grid)-1, len(x_grid)-1))
ch_grid = np.full((len(y_grid)-1, len(x_grid)-1), -1, dtype=int)

# Fill in grid only if signal >= min_total_peaks
for (x_val, y_val), (ch_val, sig_val) in heatmap.items():
    if sig_val >= min_total_peaks:
        ix = np.searchsorted(x_grid, x_val) - 1
        iy = np.searchsorted(y_grid, y_val) - 1
        if 0 <= ix < signal_grid.shape[1] and 0 <= iy < signal_grid.shape[0]:
            signal_grid[iy, ix] = sig_val
            ch_grid[iy, ix] = ch_val

# Plot
plt.figure(figsize=(10, 8))
mesh = plt.pcolormesh(
    x_grid, y_grid, signal_grid,
    cmap='viridis',
    shading='auto',
)
plt.colorbar(mesh, label="Total signals", fraction=0.046, pad=0.04)

# Overlay channel labels
for iy in range(signal_grid.shape[0]):
    for ix in range(signal_grid.shape[1]):
        if ch_grid[iy, ix] != -1:
            x_text = (x_grid[ix] + x_grid[ix+1]) / 2
            y_text = (y_grid[iy] + y_grid[iy+1]) / 2
            plt.text(
                x_text, y_text, str(ch_grid[iy, ix]),
                color='white',
                ha='center', va='center',
                fontsize=8, fontweight='bold'
            )

plt.xlabel("Laser X (mm)")
plt.ylabel("Laser Y (mm)")
plt.title("Total signals heatmap with top channel labels")
plt.gca().set_aspect('equal')
plt.gca().invert_yaxis()
plt.savefig(f"heatmap_total_signals_fixedgrid.png")
plt.close()
print(f"Heatmap saved as heatmap_total_signals_fixedgrid.png")
