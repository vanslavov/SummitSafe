#ifndef SENSOR_ACCEL_H
#define SENSOR_ACCEL_H

#include <Arduino.h>
#include <DFRobot_LIS2DW12.h>

class AccelerometerSensor {
public:
    // Initialize the LIS2DW12 (accelerometer) sensor
    bool begin();

    // Read X, Y, Z acceleration in g
    bool readAcceleration(float &x, float &y, float &z);

private:
    DFRobot_LIS2DW12_I2C sensor;
    bool initialized = false;
};

#endif 
