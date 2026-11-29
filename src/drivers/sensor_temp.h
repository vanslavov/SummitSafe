
#ifndef SENSOR_TEMP_H
#define SENSOR_TEMP_H

#include <Arduino.h>
#include <Adafruit_MCP9808.h>

class TemperatureSensor {
public:
    // Initialize the MCP9808 sensor
    bool begin();

    // Read temperature in degrees Celsius
    bool readCelsius(float &temperatureC); // by reference because we want to modify the value of temperatureC in the calling function

private:
    // MCP9808 library object
    Adafruit_MCP9808 mcp9808;

    // Track whether initialization succeeded
    bool initialized = false;
};

#endif
