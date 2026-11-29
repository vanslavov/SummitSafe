
#include "sensor_accel.h"
#include "../../include/config.h"

// =====================================
// Initialize LIS2DW12 Accelerometer
// =====================================

bool AccelerometerSensor::begin() {

    // Check communication with the sensor
    initialized = sensor.begin();

    if (!initialized) {
        return false;
    }

    // Reset sensor configuration
    sensor.softReset();

    // Enable continuous data acquisition
    sensor.continRefresh(true);

    // Configure sensor output data rate
    // Convert numerical Hz setting to library enum
    switch (Config::ACCEL_SAMPLE_RATE_HZ) {

        case 25:
            sensor.setDataRate(
                DFRobot_LIS2DW12::eRate_25hz
            );
            break;

        case 50:
            sensor.setDataRate(
                DFRobot_LIS2DW12::eRate_50hz
            );
            break;

        case 100:
            sensor.setDataRate(
                DFRobot_LIS2DW12::eRate_100hz
            );
            break;

        case 200:
            sensor.setDataRate(
                DFRobot_LIS2DW12::eRate_200hz
            );
            break;

        default:
            // Default to 50 Hz if unsupported
            sensor.setDataRate(
                DFRobot_LIS2DW12::eRate_50hz
            );
            break;
    }

    // Measurement range: +/- 2g
    sensor.setRange(
        DFRobot_LIS2DW12::e2_g
    );

    // Enable low-pass filtering
    sensor.setFilterPath(
        DFRobot_LIS2DW12::eLPF
    );

    // Configure filter bandwidth
    sensor.setFilterBandwidth(
        DFRobot_LIS2DW12::eRateDiv_4
    );

    // Continuous low-power, low-noise operation
    sensor.setPowerMode(
        DFRobot_LIS2DW12::eContLowPwrLowNoise2_14bit
    );

    return true;
}

// =====================================
// Read X, Y, Z Acceleration
// =====================================

bool AccelerometerSensor::readAcceleration(
    float &x, float &y, float &z
) {

    if (!initialized) {
        return false;
    }

    // DFRobot library returns acceleration in mg
    // Convert milligravity (mg) to gravity units (g)
    x = sensor.readAccX() / 1000.0f;
    y = sensor.readAccY() / 1000.0f;
    z = sensor.readAccZ() / 1000.0f;

    return true;
}
