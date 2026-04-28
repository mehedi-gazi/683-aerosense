/*
 * Aero-Sense: Real-time Respiratory Phenotyping Inference
 * 
 * This sketch demonstrates how to run an Edge Impulse 
 * exported audio classification model on the Arduino Nano 33 BLE Sense.
 * 
 * Requirements:
 * 1. Export your model from Edge Impulse as an Arduino Library.
 * 2. Add the .zip library to your Arduino IDE (Sketch > Include Library).
 * 3. Change 'YOUR_EDGE_IMPULSE_LIBRARY_NAME' below to match your project name.
 */

// #include <YOUR_EDGE_IMPULSE_LIBRARY_NAME_inferencing.h>
// Note: Uncomment the line above and replace it with your actual generated header file name.
#include <PDM.h>

/** Audio buffers, pointers and selectors */
typedef struct {
    int16_t *buffer;
    uint8_t buf_ready;
    uint32_t buf_count;
    uint32_t n_samples;
} inference_t;

static inference_t inference;
static signed short sampleBuffer[2048];
static bool debug_nn = false; // Set this to true to see e.g. features generated from the raw signal

// Fallback stub definitions to allow this template to compile without the library
#ifndef EI_CLASSIFIER_SLICES_PER_MODEL_WINDOW
#define EI_CLASSIFIER_SLICES_PER_MODEL_WINDOW 1
#define EI_CLASSIFIER_RAW_SAMPLE_COUNT 32000
#define EI_CLASSIFIER_LABEL_COUNT 3
const char* ei_classifier_inferencing_categories[] = { "Background_Noise", "Normal_Breathing", "Wheeze" };
typedef struct { float value; } ei_impulse_result_classification_t;
typedef struct { ei_impulse_result_classification_t classification[3]; } ei_impulse_result_t;
#endif

void setup() {
    Serial.begin(115200);
    // while (!Serial); // Optional: Wait for serial terminal

    Serial.println("Aero-Sense: Inferencing starting...");

    // Summary of inferencing settings (from Edge Impulse library)
    // Serial.println(EI_CLASSIFIER_RAW_SAMPLE_COUNT);
    // Serial.println(EI_CLASSIFIER_SLICE_SIZE);
    
    // Allocate memory for audio buffer
    inference.buffer = (int16_t *)malloc(EI_CLASSIFIER_RAW_SAMPLE_COUNT * sizeof(int16_t));
    
    if (!inference.buffer) {
        Serial.println("ERR: Failed to allocate audio buffer");
        return;
    }

    // Setup PDM microphone
    PDM.onReceive(pdm_data_ready_inference_callback);
    PDM.setBufferSize(4096);

    // Initialize PDM (mono, 16 kHz)
    if (!PDM.begin(1, 16000)) {
        Serial.println("ERR: Failed to start PDM!");
        while (1);
    }
}

void loop() {
    // 1. Record audio (wait for the buffer to fill)
    bool m = microphone_inference_record();
    if (!m) {
        Serial.println("ERR: Failed to record audio...");
        return;
    }

    // 2. Wrap the buffer to provide data to Edge Impulse
    /* 
    // Uncomment when library is included
    signal_t signal;
    signal.total_length = EI_CLASSIFIER_RAW_SAMPLE_COUNT;
    signal.get_data = &microphone_audio_signal_get_data;
    ei_impulse_result_t result = { 0 };

    EI_IMPULSE_ERROR res = run_classifier(&signal, &result, debug_nn);
    if (res != EI_IMPULSE_OK) {
        Serial.println("ERR: Classifier returned error");
        return;
    }
    */

    // 3. Print the predictions
    Serial.println("Predictions:");
    /*
    // Uncomment when library is included
    for (uint16_t i = 0; i < EI_CLASSIFIER_LABEL_COUNT; i++) {
        Serial.print(ei_classifier_inferencing_categories[i]);
        Serial.print(": ");
        Serial.println(result.classification[i].value, 5);

        // Trigger logic if Wheeze is detected with high confidence
        if (strcmp(ei_classifier_inferencing_categories[i], "Wheeze") == 0 && result.classification[i].value > 0.8) {
             Serial.println("ALERT: Wheezing detected!");
             // E.g., Turn on red LED, send BLE notification
        }
    }
    */
    delay(500); // Wait before next inference
}

/**
 * PDM buffer full callback
 */
static void pdm_data_ready_inference_callback(void) {
    int bytesAvailable = PDM.available();
    int bytesRead = PDM.read((char *)&sampleBuffer[0], bytesAvailable);

    if (inference.buf_ready == 0) {
        for (int i = 0; i < bytesRead>>1; i++) {
            inference.buffer[inference.buf_count++] = sampleBuffer[i];

            if (inference.buf_count >= inference.n_samples) {
                inference.buf_count = 0;
                inference.buf_ready = 1;
                break;
            }
        }
    }
}

/**
 * Blocking wait for audio buffer to fill
 */
static bool microphone_inference_record(void) {
    inference.buf_ready = 0;
    inference.buf_count = 0;
    inference.n_samples = EI_CLASSIFIER_RAW_SAMPLE_COUNT;

    while (inference.buf_ready == 0) {
        delay(10);
    }
    return true;
}

/**
 * Signal wrap function
 */
static int microphone_audio_signal_get_data(size_t offset, size_t length, float *out_ptr) {
    numpy::int16_to_float(&inference.buffer[offset], out_ptr, length);
    return 0;
}