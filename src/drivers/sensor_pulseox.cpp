#include "sensor_pulseox.h"
#include "../../include/config.h"
#include <Wire.h>

// =====================================
// Initialize MAX30101 Photodetector
// =====================================

bool PulseOxSensor::begin() {

    // Initialize sensor on the shared I2C bus
    initialized = sensor.begin(
        Wire,
        I2C_SPEED_STANDARD
    );

    if (!initialized) {
        return false;
    }

    // Configure sensor using centralized constants
    sensor.setup(
        Config::PULSE_LED_BRIGHTNESS,
        Config::PULSE_SAMPLE_AVERAGE,
        Config::PULSE_LED_MODE,
        Config::PULSE_SAMPLE_RATE_HZ,
        Config::PULSE_WIDTH_US,
        Config::PULSE_ADC_RANGE
    );

    return true;
}

// =====================================
// Collect Optical Measurements
// =====================================

bool PulseOxSensor::update() {

    if (!initialized) {
        return false;
    }

    // Read newly available samples from hardware FIFO
    sensor.check();

    bool newData = false;

    // Retrieve all available records
    while (sensor.available()) {

        // Save latest red and infrared readings
        redValue = sensor.getFIFORed();
        irValue = sensor.getFIFOIR();

        // Advance to next FIFO record
        sensor.nextSample();

        newData = true;
    }

    return newData;
}

// =====================================
// Return Latest Red Measurement
// =====================================

uint32_t PulseOxSensor::getRed() const {
    return redValue;
}

// =====================================
// Return Latest Infrared Measurement
// =====================================

uint32_t PulseOxSensor::getIR() const {
    return irValue;
}
