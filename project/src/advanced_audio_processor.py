import os
import pandas as pd
import librosa
import soundfile as sf
import numpy as np
from tqdm import tqdm
import glob

# --- CONFIGURATION ---
INPUT_DIR = r"C:\Users\mehedi-gazi\Desktop\683-cw2-aerosense\ICBHI_final_database"
OUTPUT_DIR = r"C:\Users\mehedi-gazi\Desktop\683-cw2-aerosense\project\processed_dataset"
TARGET_SR = 16000
CHUNK_DURATION = 2.0  # Seconds
AUGMENT_FACTOR = 2    # How many augmented versions per original segment

def create_folders():
    for label in ['Wheeze', 'Normal', 'Background']:
        os.makedirs(os.path.join(OUTPUT_DIR, label), exist_ok=True)

def augment_audio(y, sr):
    """
    High-standard augmentation for 'wild' domestic simulation.
    """
    choice = np.random.randint(0, 3)
    
    if choice == 0:
        # Add White Noise
        noise_amp = 0.005 * np.random.uniform() * np.amax(y)
        y = y + noise_amp * np.random.normal(size=y.shape)
    elif choice == 1:
        # Pitch Shift
        n_steps = np.random.uniform(-1.5, 1.5)
        y = librosa.effects.pitch_shift(y, sr=sr, n_steps=n_steps)
    else:
        # Time Stretch
        rate = np.random.uniform(0.9, 1.1)
        y = librosa.effects.time_stretch(y, rate=rate)
        # Ensure it stays the right length
        if len(y) > int(sr * CHUNK_DURATION):
            y = y[:int(sr * CHUNK_DURATION)]
        else:
            y = np.pad(y, (0, int(sr * CHUNK_DURATION) - len(y)))
            
    return y

def extract_segments():
    print("Step 1: Parsing ICBHI Annotations and Extracting Segments...")
    txt_files = glob.glob(os.path.join(INPUT_DIR, "*.txt"))
    
    segment_counts = {'Wheeze': 0, 'Normal': 0}
    
    for txt_file in tqdm(txt_files):
        base_name = os.path.basename(txt_file).replace(".txt", "")
        wav_file = txt_file.replace(".txt", ".wav")
        
        if not os.path.exists(wav_file):
            continue
            
        # Load audio once per file
        full_audio, sr = librosa.load(wav_file, sr=TARGET_SR)
        
        # Read annotations
        annotations = pd.read_csv(txt_file, sep='\t', header=None, 
                                 names=['start', 'end', 'crackle', 'wheeze'])
        
        for idx, row in annotations.iterrows():
            start_idx = int(row['start'] * TARGET_SR)
            end_idx = int(row['end'] * TARGET_SR)
            segment = full_audio[start_idx:end_idx]
            
            # Determine Label
            label = None
            if row['wheeze'] == 1:
                label = 'Wheeze'
            elif row['crackle'] == 0 and row['wheeze'] == 0:
                label = 'Normal'
            
            if label:
                # Standardize to CHUNK_DURATION (2s)
                target_len = int(TARGET_SR * CHUNK_DURATION)
                if len(segment) > target_len:
                    segment = segment[:target_len]
                else:
                    segment = np.pad(segment, (0, target_len - len(segment)))
                
                # Save Original
                out_name = f"{base_name}_seg{idx}.wav"
                sf.write(os.path.join(OUTPUT_DIR, label, out_name), segment, TARGET_SR)
                segment_counts[label] += 1
                
                # Apply Augmentation
                for a in range(AUGMENT_FACTOR):
                    aug_seg = augment_audio(segment, TARGET_SR)
                    aug_name = f"{base_name}_seg{idx}_aug{a}.wav"
                    sf.write(os.path.join(OUTPUT_DIR, label, aug_name), aug_seg, TARGET_SR)

    print(f"Extraction complete. Found: {segment_counts}")

def generate_background_placeholders():
    """
    Since ICBHI is clinical, we create background noise from low-energy 
    segments or generate Brownian noise as a temporary placeholder.
    """
    print("Step 2: Generating Background Noise Placeholders...")
    target_len = int(TARGET_SR * CHUNK_DURATION)
    for i in range(50):
        # Generate Brownian Noise (simulates domestic background better than white noise)
        white = np.random.normal(0, 1, target_len)
        brownian = np.cumsum(white)
        brownian = brownian / np.max(np.abs(brownian)) * 0.01 # Very low volume
        sf.write(os.path.join(OUTPUT_DIR, 'Background', f"bg_gen_{i}.wav"), brownian, TARGET_SR)

if __name__ == "__main__":
    create_folders()
    extract_segments()
    generate_background_placeholders()
    print("\n--- DONE ---")
    print(f"Dataset ready at: {OUTPUT_DIR}")
    print("Next step: Upload these folders to Edge Impulse.")
