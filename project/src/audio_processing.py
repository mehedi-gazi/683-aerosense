import os
import glob
import librosa
import soundfile as sf
import numpy as np

def augment_audio(y, sr):
    """
    Applies data augmentation to simulate 'wild' domestic environments.
    """
    # 1. Add slight white noise
    noise_amp = 0.005 * np.random.uniform() * np.amax(y)
    y_noise = y + noise_amp * np.random.normal(size=y.shape)
    
    # 2. Random Pitch Shift (between -1 and 1 semitone)
    n_steps = np.random.uniform(-1, 1)
    y_shifted = librosa.effects.pitch_shift(y_noise, sr=sr, n_steps=n_steps)
    
    return y_shifted

def process_audio(input_dir, output_root, target_sr=16000, chunk_duration=2.0):
    """
    Processes, chunks, augments, and saves audio for Edge Impulse.
    """
    categories = ['Wheeze', 'Normal_Breathing', 'Background_Noise']
    samples_per_chunk = int(target_sr * chunk_duration)

    for category in categories:
        input_path = os.path.join(input_dir, category)
        output_path = os.path.join(output_root, category)
        os.makedirs(output_path, exist_ok=True)
        
        # Get all wav files in category
        files = glob.glob(os.path.join(input_path, "*.wav"))
        
        print(f"Processing {len(files)} files in category: {category}")
        
        for file_path in files:
            file_name = os.path.basename(file_path).replace(".wav", "")
            
            # Load and resample to 16kHz
            y, sr = librosa.load(file_path, sr=target_sr)
            
            # Split into 2-second chunks
            for i, start_sample in enumerate(range(0, len(y), samples_per_chunk)):
                chunk = y[start_sample : start_sample + samples_per_chunk]
                
                # Only keep full 2-second chunks
                if len(chunk) < samples_per_chunk:
                    continue
                
                # Apply augmentation only to clinical data (Wheeze/Normal_Breathing)
                if category in ['Wheeze', 'Normal_Breathing']:
                    chunk = augment_audio(chunk, target_sr)
                
                # Save chunk
                output_filename = f"{file_name}_chunk{i}.wav"
                sf.write(os.path.join(output_path, output_filename), chunk, target_sr)

if __name__ == "__main__":
    # Update these paths for your environment
    INPUT_DIRECTORY = "data/raw" 
    OUTPUT_DIRECTORY = "data/processed_edge_impulse"
    
    process_audio(INPUT_DIRECTORY, OUTPUT_DIRECTORY)
    print("Processing complete. Files ready for Edge Impulse upload.")