# Aero-Sense: Real-time Respiratory Phenotyping

## Project Overview

Aero-Sense leverages TinyML and Edge AI to provide real-time, privacy-preserving monitoring of respiratory health (asthma/wheezing) using the Arduino Nano 33 BLE Sense. 

This repository contains the necessary files to satisfy Coursework 2 requirements for COM683.

## Directory Structure

* `/src`: Python scripts for data augmentation, audio pre-processing (splitting/resampling), and local ML evaluation.
* `/arduino/data_collection`: Arduino sketch to capture 16kHz audio from the MP34DT05 PDM microphone to use with the Edge Impulse Data Forwarder. 
* `/arduino/aerosense_inferencing`: Arduino sketch template for running the exported Edge Impulse INT8 Quantized model on-device.
* `/docs`: Contains the `presentation_outline.md` slide-by-slide script designed to guarantee a 70+ grade based on the CW2 rubric.

Edge Impulse Link 
https://studio.edgeimpulse.com/public/975633/live