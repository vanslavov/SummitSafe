
#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

namespace Config { 

    // use constexpr here for compile-time constants, which can't change during runtime

    // Serial communication
    constexpr uint32_t SERIAL_BAUD_RATE = 115200;

    // Emergency algorithm timing
    constexpr uint32_t PENDING_TIMEOUT_MS = 120000; // 2 minutes to cancel pending
    constexpr uint32_t SEND_INTERVAL_MS = 300000; // Send message every 5 minutes

    // Emergency flags (3 flags required to trigger emergency message)
    constexpr uint8_t REQUIRED_RISK_FLAGS = 3;

    // Hardware
    constexpr uint8_t STATUS_LED_PIN = LED_BUILTIN;
    
    // ------------------------------------------------
    // MCP9808 Temperature sensor polling interval
    constexpr uint32_t TEMP_POLL_INTERVAL_MS = 250; // in ms
    
    // ------------------------------------------------
    // LIS2DW12 Accelerometer constants
    constexpr uint16_t ACCEL_SAMPLE_RATE_HZ = 50;
    constexpr uint32_t ACCEL_POLL_INTERVAL_MS = 100;

    // ------------------------------------------------
    // MAX30101 Photodetector constants
    constexpr uint16_t PULSE_SAMPLE_RATE_HZ = 100; // sensor's configured optical sampling rate before FIFO averaging
    
    // LED drive amplitude (0x00 to 0xFF). 
    //0x1F = 31 decimal, approximately 6.4 mA. LED drive current in the SparkFun configuration.
    constexpr uint8_t PULSE_LED_BRIGHTNESS = 0x1F;

    // Number of consecutive samples averaged into one FIFO record. Reduces noise but also reduces the effective FIFO output rate.
    constexpr uint8_t PULSE_SAMPLE_AVERAGE = 4;

    // Select enabled LED channels:
    // 1 = Red only
    // 2 = Red + Infrared
    // 3 = Red + Infrared + Green
    constexpr uint8_t PULSE_LED_MODE = 2;

    // Duration of each LED pulse in microseconds.
    // 411 us selects the 18-bit ADC resolution setting.
    constexpr uint16_t PULSE_WIDTH_US = 411;

    // ADC full-scale photodiode current range, in nA.
    // 4096 nA provides relatively high sensitivity.
    constexpr uint16_t PULSE_ADC_RANGE = 4096;


    // ------------------------------------------------
    // Print intervals for sensor data
    constexpr uint32_t PULSE_PRINT_INTERVAL_MS = 250;
    
    // Interval between combined sensor data lines
    constexpr uint32_t SENSOR_PRINT_INTERVAL_MS = 250;
}

#endif 
