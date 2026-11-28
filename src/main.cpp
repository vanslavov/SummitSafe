
#include <Arduino.h>
#include "../include/config.h"
#include "logic/emergency_fsm.h"

// =======================================
// Global FSM Object
// =======================================

EmergencyFSM emergency;

SystemState previousState = SystemState::POLLING;


// =======================================
// Helper: Convert state to text
// =======================================

const char* stateName(SystemState state) {
    switch (state) {
        case SystemState::POLLING:
            return "POLLING";

        case SystemState::PENDING:
            return "PENDING";

        case SystemState::SENDING:
            return "SENDING";
    }

    return "UNKNOWN";
}


// =======================================
// Print current system status
// =======================================

void printStatus() {
    Serial.print("[STATUS] State: ");
    Serial.println(stateName(emergency.getState()));

    if (emergency.getState() == SystemState::PENDING) {
        uint32_t remaining =
            emergency.getPendingTimeRemaining();

        Serial.print("[STATUS] Time remaining: ");
        Serial.print((remaining + 999UL) / 1000UL);
        Serial.println(" seconds");
    }
}


// =======================================
// Serial Commands
// =======================================

void processCommand(char command) {

    switch (command) {

        case 'm':
            // Simulate manual emergency button
            emergency.triggerEmergency();
            Serial.println("[INPUT] Manual trigger requested");
            break;

        case 'c':
            // Attempt to dismiss emergency
            if (emergency.dismissEmergency()) {
                Serial.println("[INPUT] Emergency dismissed");
            } else {
                Serial.println("[INPUT] Dismissal not allowed");
            }
            break;

        case 'r':
            // Development-only reset
            emergency.reset();
            Serial.println("[INPUT] System reset");
            break;

        case 's':
            // Display current FSM state
            printStatus();
            break;

        default:
            // Ignore newline and other characters
            break;
    }
}


// =======================================
// Arduino Setup
// =======================================

void setup() {
    Serial.begin(Config::SERIAL_BAUD_RATE);

    pinMode(Config::STATUS_LED_PIN, OUTPUT);

    emergency.begin();

    previousState = emergency.getState();

    Serial.println("=================================");
    Serial.println("       SummitSafe Firmware       ");
    Serial.println("=================================");

    Serial.println("[SYSTEM] FSM initialized");
    Serial.println("[SYSTEM] Commands: m, c, r, s");

    printStatus();
}


// =======================================
// Arduino Main Loop
// =======================================

void loop() {

    // 1. Read Serial Monitor commands
    while (Serial.available() > 0) {
        char command = Serial.read();
        processCommand(command);
    }

    // 2. Update the emergency FSM
    emergency.update();

    // 3. Detect state changes
    SystemState currentState = emergency.getState();

    if (currentState != previousState) {
        Serial.print("[STATE] ");
        Serial.print(stateName(previousState));
        Serial.print(" -> ");
        Serial.println(stateName(currentState));

        previousState = currentState;
    }

    // 4. Handle simulated transmission requests
    if (emergency.consumeSendRequest()) {
        Serial.println(
            "[SIMULATION] Emergency message requested"
        );
        Serial.println(
            "[SIMULATION] No actual RF transmission"
        );
    }

    // 5. LED feedback for current state
    uint32_t now = millis();

    bool ledOn = false;

    switch (currentState) {

        case SystemState::POLLING:
            // Slow blink (1 second on/off)
            ledOn = (now / 1000UL) % 2UL == 0;
            break;

        case SystemState::PENDING:
            // Fast blink (200 ms on/off)
            ledOn = (now / 200UL) % 2UL == 0;
            break;

        case SystemState::SENDING:
            // LED stays on
            ledOn = true;
            break;
    }

    digitalWrite(
        Config::STATUS_LED_PIN,
        ledOn ? HIGH : LOW
    );
}
