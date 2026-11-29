
#include "sensor_temp.h"
#include <Wire.h>
#include <math.h>

// Initialize MCP9808 temperature sensor
bool TemperatureSensor::begin() {

    // Initialize the I2C bus
    Wire.begin();

    // MCP9808 default I2C address: 0x18
    initialized = mcp9808.begin(0x18);

    return initialized;
}

// Read temp in Celsius
bool TemperatureSensor::readCelsius(float &temperatureC) {

    // Cannot read if initialization failed
    if (!initialized) {
        return false;
    }

    // Read temperature from sensor
    float reading = mcp9808.readTempC();

    // Reject invalid numeric results
    if (!isfinite(reading)) {
        return false;
    }

    // Store temperature in output variable
    temperatureC = reading;

    return true;
}
