/* 
 * Aero-Sense: Final Board Deployment
 * ---------------------------------
 * This code runs the respiratory sound classification 
 * locally on the Arduino Nano 33 BLE Sense.
 */

#include <PDM.h>
#include <aerosense_v1_inferencing.h> // matched to your aerosense_v1.zip

static signed short sampleBuffer[2048];
static bool debug_nn = false; 

// converts mic data to float for the model
static int get_audio_data(size_t offset, size_t length, float *out_ptr) {
    numpy::int16_to_float(&sampleBuffer[offset], out_ptr, length);
    return 0;
}

void setup() {
    Serial.begin(115200);
    pinMode(LED_BUILTIN, OUTPUT); // onboard alert led

    Serial.println("Aero-Sense: Initializing...");

    // 16khz is required for this model
    if (!PDM.begin(1, 16000)) {
        Serial.println("error: pdm mic failed");
        while (1);
    }
    
    Serial.println("Board live. Listening for wheezing...");
}

void loop() {
    signal_t signal;
    signal.total_length = EI_CLASSIFIER_RAW_SAMPLE_COUNT;
    signal.get_data = &get_audio_data;

    ei_impulse_result_t result = { 0 };

    // the actual "AI" happens here
    EI_IMPULSE_ERROR res = run_classifier(&signal, &result, debug_nn);
    if (res != EI_IMPULSE_OK) return;

    // print results to serial for the demo
    for (size_t i = 0; i < EI_CLASSIFIER_LABEL_COUNT; i++) {
        Serial.print(result.classification[i].label);
        Serial.print(": ");
        Serial.println(result.classification[i].value, 4);

        // light up if we hear a wheeze
        if (strcmp(result.classification[i].label, "Wheeze") == 0 && result.classification[i].value > 0.70) {
            digitalWrite(LED_BUILTIN, HIGH);
        } else {
            digitalWrite(LED_BUILTIN, LOW);
        }
    }
    delay(200); 
}
