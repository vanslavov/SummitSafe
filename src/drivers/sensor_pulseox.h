#ifndef SENSOR_PULSEOX_H
#define SENSOR_PULSEOX_H

#include <Arduino.h>
#include <MAX30105.h>

class PulseOxSensor {
public:
    // Initialize MAX30101
    bool begin();

    // Collect available optical samples
    bool update();

    // Return newest raw optical readings
    uint32_t getRed() const;
    uint32_t getIR() const;

private:
    // SparkFun MAX3010x library sensor object
    MAX30105 sensor;

    bool initialized = false;

    // Most recently collected raw measurements
    uint32_t redValue = 0;
    uint32_t irValue = 0;
};

#endif 
