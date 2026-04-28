# COM683 CW2 Presentation Outline: Aero-Sense (Aiming for 80-100% "High 1st")

This slide deck outline maps directly to the CW2 Rubric to guarantee maximum marks. **Total Time: ~12 minutes.**

## Slide 1: Problem Summary (5%)
**Content:** 
*   **The "Silent" Crisis:** 5.4 million people in the UK receive asthma treatment. Nocturnal (night-time) wheezing often goes unnoticed.
*   **The Gap:** Current monitoring relies on manual, subjective peak-flow meters. 
*   **The Edge AI Solution:** We need 24/7 automated monitoring during "silent hours". Edge AI is uniquely suited because it offers zero-latency detection without relying on battery-draining, privacy-invading cloud streams.

## Slide 2: Description of Solution - Addressing the Problem (5%)
**Content:**
*   **The Solution:** Aero-Sense. A wearable sensor-fusion system powered by the Arduino Nano 33 BLE Sense (Cortex-M4F). 
*   **Hardware Innovation:** It uses a high-SNR PDM microphone (MP34DT05) for acoustic wheeze detection, while simultaneously tracking environmental "contextual triggers" (HTS221 Temp/Humidity) that current research misses. 
*   **Justification:** The nRF52840's FPU allows real-time Fast Fourier Transforms (FFT) locally, keeping the device independent of a network.

## Slide 3: Description of Solution - Sensitivity to Context (5%)
**Content:** 
*   **Ethical (Privacy-by-Design):** Raw audio of potentially vulnerable patients (e.g., minors) is ethically sensitive. Our solution never stores or transmits audio. It exists in a 2-second volatile RAM buffer for inference, then is immediately purged.
*   **Technical (Power):** Addressed the "Power Paradox" of continuous AI by using the nRF52840's System-on-Idle mode.
*   **Social (Adherence):** Designed as an aesthetic wearable rather than bulky clinical gear to reduce stigma.

## Slide 4: Data Collection Methodology (7.5%)
**Content:** 
*   **Datasets Used:** Combined the standard ICBHI 2017 respiratory dataset with custom domestic background noises.
*   **The "Generalization Crisis":** Standard datasets are dominated by clinical COPD sounds. We addressed this by augmenting the data.
*   **Structuring:** Split into 3 classes: `Wheeze`, `Normal_Breathing`, and `Background_Noise`.

## Slide 5: Data Collection - Processing & Augmentation (7.5%)
**Content:** 
*   **Pre-processing Pipeline:** We wrote a custom Python script using `librosa` to resample everything to 16kHz (optimal for the Nano 33 BLE Sense PDM mic) and split into exactly 2-second overlapping chunks.
*   **Creative Innovation (Data Augmentation):** To simulate the "Wild" environment (fans, bedding friction), we injected synthetic white noise and pitch-shifting into the clinical samples. 
*   **Validation Split:** Ensured a strict 80/20 train/test split to prevent data leakage.

## Slide 6: Implementation of ML - Pipeline Overview (6%)
**Content:** 
*   **Impulse Design:** 2000ms window size, 500ms window increase.
*   **Feature Extraction (MFCC):** Audio is transformed via FFT into Mel-frequency Cepstral Coefficients.
*   **Why MFCC over Raw Audio or Spectrograms?** It compresses 1D audio into a 2D "Acoustic Image", isolating the human vocal tract frequencies and aggressively reducing the feature set to fit within the Nano's 256KB RAM.

## Slide 7: Implementation of ML - Classification Model (7%)
**Content:** 
*   **The Architecture:** A 1D Convolutional Neural Network (CNN) optimized with Depth-wise Separable Convolutions.
*   **Hyperparameters:** Learning rate (e.g., 0.005), Batch size (32), and Dropout layers (0.25 rate) used specifically to prevent overfitting on the augmented dataset.
*   **Why this classifier?** CNNs excel at spatial pattern recognition within MFCC grids, far outperforming standard Dense Neural Networks for audio. 

## Slide 8: Implementation of ML - Quantization & Deployment (7%)
**Content:** 
*   **Post-Training Quantization:** The model weights were converted from Float32 to INT8 (8-bit Integer) via TensorFlow Lite Micro. 
*   **The Impact:** This reduced model size by ~75% and enabled DSP hardware acceleration on the Cortex-M4, dropping inference latency to <150ms without significantly sacrificing accuracy.

## Slide 9: Critical Evaluation - Performance Metrics (7%)
**Content:** 
*   **Accuracy & F1 Score:** Present your Edge Impulse Confusion Matrix. Discuss the overall accuracy.
*   **Deep Analysis:** Highlight the F1 score for the 'Wheeze' class specifically, as False Negatives (missing a wheeze) are more clinically dangerous than False Positives (classifying background as a wheeze). 
*   **What was misclassified?** Note if 'Normal_Breathing' was occasionally confused with 'Background_Noise' due to low signal amplitude.

## Slide 10: Critical Evaluation - On-Device vs. Local (6%)
**Content:** 
*   **The Trade-off:** Compare the Float32 model performance vs. the INT8 model. 
*   **On-Device Profiling:** Discuss the Peak RAM Usage (e.g., 18.4K) and Flash Usage (e.g., 34.0K). Emphasize that the solution comfortably fits on the device, leaving room for future sensor-fusion logic.

## Slide 11: Critical Evaluation - Future Improvements (7%)
**Content:** 
*   **Limitations:** The current model is susceptible to "distractor" noises like speech or TV audio.
*   **Future Innovation (Hybrid VAD-CNN):** Propose implementing a low-power Vocal Activity Detection (VAD) filter *before* the CNN. The VAD would ignore standard speech frequencies, waking the heavy CNN only for specific respiratory bandwidths (400Hz – 1600Hz), vastly improving battery life.

## Slide 12: Demonstration (10%)
**Content:** 
*   **Live/Video Demo:** Show a split screen. 
*   **Action:** Play a 'Wheeze' sound from a phone speaker near the Arduino Nano 33 BLE Sense.
*   **Result:** Show the Arduino Serial Monitor instantly classifying the sound with a high confidence score (>0.80), triggering an on-board LED. 
*   **Sign-off:** Conclude the presentation.