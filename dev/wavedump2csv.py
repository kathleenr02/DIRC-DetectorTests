import os
import argparse
import numpy as np
import pandas as pd
import matplotlib.pyplot as plt

def process_waveform_file(filepath, output_csv, max_events=None):
    """
    Process a waveform text file and extract key features into a CSV
    Also keeps full waveforms in a numpy array
    
    Parameters:
    -----------
    filepath: str
        Input text file path
    output_csv: str
        Output CSV file path
    max_events: int or None
        Maximum number of events to process (None for all)
    
    Returns:
    --------
    np.array
        Array of waveforms with shape (n_events, 1024)
    pd.DataFrame
        DataFrame with extracted features
    """
    # Check if file exists
    if not os.path.exists(filepath):
        raise FileNotFoundError(f"File not found: {filepath}")
        
    print(f"Processing {filepath}")
    
    # Initialize lists and arrays
    events = []
    current_event = []
    event_number = 0
    waveforms = []
    
    with open(filepath, 'r') as f:
        for line in f:
            if max_events and event_number >= max_events:
                break
                
            try:
                value = float(line.strip())
                current_event.append(value)
                
                if len(current_event) == 1024:
                    waveforms.append(current_event)
                    
                    baseline = np.mean(current_event[:10])
                    max_value = np.max(current_event)
                    min_value = np.min(current_event)
                    integral = np.sum(current_event)
                    
                    events.append({
                        'event_number': event_number,
                        'baseline': baseline,
                        'max_amplitude': max_value,
                        'min_amplitude': min_value,
                        'integral': integral,
                        'waveform': ','.join(map(str, current_event))  # Simple string join
                    })
                    
                    if event_number % 1000 == 0:
                        print(f"Processed {event_number} events...")
                    
                    current_event = []
                    event_number += 1
                    
            except ValueError:
                continue
    
    waveforms = np.array(waveforms)
    df = pd.DataFrame(events)
    
    # Create output directory if it doesn't exist
    os.makedirs(os.path.dirname(output_csv), exist_ok=True)
    
    # Save features to CSV
    df.to_csv(output_csv, index=False)
    
    print(f"Completed processing {event_number} events")
    print(f"Waveform array shape: {waveforms.shape}")
    print(f"Saved features to: {output_csv}")
    
    return waveforms, df

def main():
    parser = argparse.ArgumentParser(description='Process waveform data files')
    parser.add_argument('--path', type=str, default="/w/work5/home/andrewc/MCP/Hamatsu/",
                        help='Path to data directory')
    parser.add_argument('--channel', type=int, default=0,
                        help='Channel number to process')
    parser.add_argument('--max_events', type=int, default=None,
                        help='Maximum number of events to process (None for all)')
    parser.add_argument('--output_dir', type=str, default="/w/work5/home/andrewc/MCP/processed_data",
                        help='Directory for output CSV files')
    
    args = parser.parse_args()
    
    # Construct file paths
    input_file = os.path.join(args.path, f'wave_{args.channel}.txt')
    output_file = os.path.join(args.output_dir, f'channel_{args.channel}.csv')
    
    try:
        waveforms, df = process_waveform_file(input_file, output_file, args.max_events)
        print("\nProcessing complete!")
        print(f"Summary of processed data:")
        print(df.describe())
        
    except FileNotFoundError as e:
        print(f"Error: {e}")
    except Exception as e:
        print(f"An error occurred: {e}")

if __name__ == "__main__":
    main()