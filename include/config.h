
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

}

#endif 
