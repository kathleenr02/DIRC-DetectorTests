import pandas as pd
import numpy as np
import matplotlib.pyplot as plt
import seaborn as sns

from concurrent.futures import ThreadPoolExecutor, as_completed
import os
from scipy.signal import find_peaks
from scipy.ndimage import gaussian_filter1d

import re
from collections import defaultdict

# base_dir = "/scratch2/data/Photek-12-11-2025__13_13"
base_dir = "/scratch2/data/Photek/-14-11-2025__15_40"

# Regex to match filenames like pos_125.00_87.00_Ch__12.txt
pattern = re.compile(r"pos_(\d+)\.00_(\d+)\.00_Ch__(\d+)\.txt")

# Scan directory and extract x, y, channel
grouped_positions = defaultdict(list)
for fname in os.listdir(base_dir):
    match = pattern.match(fname)
    if match:
        x, y, ch = map(int, match.groups())
        grouped_positions[(x, y)].append(ch)

print(f"Found {len(grouped_positions)} positions with data.")

# Parameters

channels = range(32)

max_events = int(5e2)

def processFile(x, y, channel):
    data = []

    file_name = f"pos_{x}.00_{y}.00_Ch__{channel}.txt"
    file_path = os.path.join(base_dir, file_name)
    if channel == 0:
        print(f"Processing position ({x}, {y})")

    event_number = 0
    current_waveform = []

    
    with open(file_path) as f:
        for line in f:
            if max_events and event_number >= max_events:
                break
            if not line.strip():
                continue
            try:
                value = float(line.strip())
                current_waveform.append(value)
                if len(current_waveform) == 1023:
                    wf = np.array(current_waveform)
                    baseline = np.mean(wf[:10])
                    wf -= baseline

                    # invert slice to find minima (negative pulses) and require a prominence
                    slice_start, slice_stop = 50, 800
                    wf_slice = -wf[slice_start:slice_stop]            # invert so minima become maxima

                    wf_slice_smooth = gaussian_filter1d(wf_slice, sigma=2)
                    peaks, props = find_peaks(
                        wf_slice_smooth,
                        prominence=15,   # higher prominence
                        distance=20,     # farther apart
                        height=5        # ignore small peaks
                    )

                    # convert to full-waveform indices and optional times (samples -> ns: sample_rate = 5 samples/ns)
                    global_peaks = peaks + slice_start
                    peak_heights = props.get('peak_heights')        # heights in inverted units (positive)
                    prominences = props.get('prominences')
                    n_peaks = len(global_peaks)
                    peak_times_ns = (global_peaks / 5.0)            # change divisor if your sampling differs

                    min_val = np.min(wf[slice_start:slice_stop])
                    data.append({
                        'event_number': event_number,
                        'laser_x': x,
                        'laser_y': y,
                        f'Ch{channel}_min_amplitude': min_val,
                        f'Ch{channel}_waveform': wf[:1000],
                        f'Ch{channel}_n_peaks': n_peaks,
                        f'Ch{channel}_peaks': global_peaks,
                        f'Ch{channel}_peak_heights': peak_heights,
                        f'Ch{channel}_prominences': prominences,
                        f'Ch{channel}_peak_times_ns': peak_times_ns,
                    })
                    current_waveform = []
                    event_number += 1

            except ValueError:
                continue

    return pd.DataFrame(data)


def process_position(x, y, channels):
    """Process all channels for one (x, y) position and return combined DataFrame."""
    dfs_channels = []
    for ch in channels:
        dftemp = processFile(x, y, ch)
        if dftemp.empty:
            continue
        dftemp['x'] = x
        dftemp['y'] = y
        dfs_channels.append(dftemp.set_index('event_number'))

    if not dfs_channels:
        return None

    combined_xy = pd.concat(dfs_channels, axis=1)
    combined_xy['x'] = x
    combined_xy['y'] = y
    return combined_xy.reset_index()

def aggregate_results(dfs_all_positions):
    """Compute top3 channels and stats per position."""
    results = []

    for df_pos in dfs_all_positions:
        if df_pos is None or df_pos.empty:
            continue
        x, y = df_pos.iloc[0]['x'], df_pos.iloc[0]['y']

        peak_sums = {}
        avg_peak_heights = {}

        for ch in channels:
            n_peaks_col = f'Ch{ch}_n_peaks'
            peak_heights_col = f'Ch{ch}_peak_heights'

            if n_peaks_col in df_pos.columns and peak_heights_col in df_pos.columns:
                total_peaks = df_pos[n_peaks_col].sum()

                all_heights = []
                for heights in df_pos[peak_heights_col].dropna():
                    if heights is not None and len(heights) > 0:
                        all_heights.extend(heights)

                avg_height = np.mean(all_heights) if all_heights else np.nan

                peak_sums[ch] = total_peaks
                avg_peak_heights[ch] = avg_height

        if peak_sums:
            top3_chs = sorted(peak_sums, key=peak_sums.get, reverse=True)[:3]
            top3_peaks = [peak_sums[ch] for ch in top3_chs]
            top3_avg_heights = [avg_peak_heights[ch] for ch in top3_chs]

            results.append({
                'x': x,
                'y': y,
                'top3_channels': top3_chs,
                'top3_peaks': top3_peaks,
                'top3_avg_heights': top3_avg_heights,
                'top_channel': top3_chs[0],
                'top_channel_mean_height': top3_avg_heights[0]
            })
    return pd.DataFrame(results)

def save_top3_to_file(res_df, filename='top3_channels_per_position.txt'):
    # Flatten x and y if they are Series
    for col in ['x', 'y']:
        res_df[col] = res_df[col].apply(lambda v: v.iloc[0] if isinstance(v, pd.Series) else v)

    # Drop duplicates
    res_df = res_df.drop_duplicates(subset=['x', 'y'])

    with open(filename, 'w') as f:
        for _, row in res_df.iterrows():
            f.write(f"x={int(row['x'])}, y={int(row['y'])} → Top Channels:\n")
            for ch, peaks, height in zip(row['top3_channels'], row['top3_peaks'], row['top3_avg_heights']):
                f.write(f"  Ch{int(ch)}: Peaks={int(peaks)}, AvgHeight={height:.2f}\n")


def plot_heatmap(res_df):
    # Ensure all columns used in pivot are scalar
    for col in ['x', 'y', 'top_channel', 'top_channel_mean_height']:
        res_df[col] = res_df[col].apply(
            lambda v: v.iloc[0] if isinstance(v, pd.Series) else v
        )

    #   Convert to numeric where needed
    res_df['x'] = pd.to_numeric(res_df['x'], errors='coerce')
    res_df['y'] = pd.to_numeric(res_df['y'], errors='coerce')
    res_df['top_channel'] = pd.to_numeric(res_df['top_channel'], errors='coerce')
    res_df['top_channel_mean_height'] = pd.to_numeric(res_df['top_channel_mean_height'], errors='coerce')

    #   Pivot tables
    pivot_height = res_df.pivot(index='y', columns='x', values='top_channel_mean_height')
    pivot_channel = res_df.pivot(index='y', columns='x', values='top_channel')

    #   Plot heatmap
    plt.figure(figsize=(12, 8))
    ax = sns.heatmap(pivot_height, annot=pivot_channel, fmt='', cmap='viridis',
                     cbar_kws={'label': 'Mean Peak Height'})
    ax.invert_yaxis()

    plt.title('Mean Peak Height of Top Channel by Position\n(Annotated with Channel ID)')
    plt.xlabel('x')
    plt.ylabel('y')
    plt.tight_layout()
    plt.show()
    plt.savefig('top_channel_mean_height_heatmap.png')

def main():

    dfs_all_positions = []

    max_workers = min(32, os.cpu_count() * 2)
    print(f"Using {max_workers} workers for parallel processing.")

    with ThreadPoolExecutor(max_workers=max_workers) as executor:
        future_to_pos = {
            executor.submit(process_position, x, y, channels): (x, y)
            for (x, y), channels in grouped_positions.items()
        }

        for future in as_completed(future_to_pos):
            pos = future_to_pos[future]
            try:
                df_pos = future.result()
                dfs_all_positions.append(df_pos)
            except Exception as e:
                print(f"Error processing position {pos}: {e}")

        # Aggregate top3 info per position
        res_df = aggregate_results(dfs_all_positions)

        if res_df.empty:
            print("No data found across positions.")
            return

        save_top3_to_file(res_df)
        plot_heatmap(res_df)

if __name__ == '__main__':
    main()
