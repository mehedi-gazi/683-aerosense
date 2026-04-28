/*
 * Aero-Sense: Respiratory Phenotyping Data Collection
 * 
 * This sketch captures audio from the MP34DT05 PDM microphone 
 * and outputs it to the Serial monitor at 16kHz, compatible with
 * the Edge Impulse Data Forwarder. 
 * 
 * It also initializes the environmental (HTS221) and inertial (LSM9DS1)
 * sensors to log context data (temperature, humidity, motion) periodically.
 * 
 * Board: Arduino Nano 33 BLE Sense
 */

#include <PDM.h>
#include <Arduino_HTS221.h>
#include <Arduino_LSM9DS1.h>

// Buffer to read samples from the microphone
short sampleBuffer[256];
// Number of samples read
volatile int samplesRead;

// Context logging timer
unsigned long lastContextLog = 0;
const int CONTEXT_INTERVAL = 1000; // Log context every 1 second

void setup() {
  Serial.begin(115200);
  while (!Serial);

  // Initialize PDM with 1 channel (mono), 16 kHz sample rate
  PDM.onReceive(onPDMdata);
  if (!PDM.begin(1, 16000)) {
    Serial.println("Failed to start PDM microphone!");
    while (1);
  }

  // Initialize Environmental Sensor
  if (!HTS.begin()) {
    Serial.println("Failed to start HTS221!");
  }

  // Initialize Inertial Sensor
  if (!IMU.begin()) {
    Serial.println("Failed to start LSM9DS1!");
  }
}

void loop() {
  // If samples are available, print them out for Edge Impulse Data Forwarder
  if (samplesRead) {
    for (int i = 0; i < samplesRead; i++) {
      // Print the audio sample
      Serial.println(sampleBuffer[i]);
    }
    // Clear the read count
    samplesRead = 0;
  }

  // Periodically log context (Temperature, Humidity, IMU) for reference
  // Note: For pure audio data forwarding, this should be disabled.
  // Uncomment the block below for multimodal data logging to a SD card or separate parser.
  /*
  if (millis() - lastContextLog >= CONTEXT_INTERVAL) {
    lastContextLog = millis();
    float temp = HTS.readTemperature();
    float hum = HTS.readHumidity();
    float x, y, z;
    if (IMU.accelerationAvailable()) {
      IMU.readAcceleration(x, y, z);
    }
    // Serial.print("Context: ");
    // Serial.print(temp); Serial.print("C, ");
    // Serial.print(hum); Serial.print("%, Accel: ");
    // Serial.print(x); Serial.print(",");
    // Serial.print(y); Serial.print(",");
    // Serial.println(z);
  }
  */
}

void onPDMdata() {
  // Query the number of bytes available
  int bytesAvailable = PDM.available();

  // Read into the sample buffer
  PDM.read(sampleBuffer, bytesAvailable);

  // 16-bit, 2 bytes per sample
  samplesRead = bytesAvailable / 2;
}