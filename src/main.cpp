#include <Arduino.h>
#include "../include/config.h"
#include "logic/emergency_fsm.h"
#include "drivers/sensor_temp.h"
#include "drivers/sensor_accel.h"
#include "drivers/sensor_pulseox.h"


// Global FSM Object
EmergencyFSM emergency;
SystemState previousState = SystemState::POLLING;

// MCP9808 temperature sensor
TemperatureSensor temperatureSensor; // instance of the temperature sensor class
bool temperatureReady = false;
uint32_t lastTemperatureRead = 0;


// LIS2DW12 accelerometer
AccelerometerSensor accelerometer; // instance of the accelerometer class
bool accelerometerReady = false;
uint32_t lastAccelRead = 0;


// MAX30101 photodetector
PulseOxSensor pulseSensor; // instance of the photodetector class
bool pulseReady = false;


// Latest sensor readings for combined output
float latestTemperature = 0.0f;

float latestAccelX = 0.0f;
float latestAccelY = 0.0f;
float latestAccelZ = 0.0f;

uint32_t latestRed = 0;
uint32_t latestIR = 0;

//  : Track which sensors have valid readings
bool temperatureDataValid = false;
bool accelDataValid = false;
bool pulseDataValid = false;

//  : Timestamp of last combined sensor output
uint32_t lastSensorPrint = 0;


// Helper: Convert state to text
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


// Print current system status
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


// Serial Commands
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


// Arduino Setup
void setup() {
    Serial.begin(Config::SERIAL_BAUD_RATE);

    pinMode(Config::STATUS_LED_PIN, OUTPUT);

    Serial.println("=================================");
    Serial.println("       SummitSafe Firmware       ");
    Serial.println("=================================");

    emergency.begin();
    previousState = emergency.getState();

    Serial.println("[SYSTEM] FSM initialized");
    Serial.println("[SYSTEM] Commands: m, c, r, s");

    // Initialize the MCP9808
    temperatureReady = temperatureSensor.begin();

    if (temperatureReady) {
        Serial.println("[TEMP] MCP9808 initialized successfully");
    } else {
        Serial.println("[TEMP] ERROR: MCP9808 not detected");
    }


    //  : Initialize the LIS2DW12 accelerometer
    accelerometerReady = accelerometer.begin();

    if (accelerometerReady) {
        Serial.println("[ACCEL] LIS2DW12 initialized successfully");
    } else {
        Serial.println("[ACCEL] ERROR: LIS2DW12 not detected");
    }


    //  : Initialize the MAX30101 photodetector
    pulseReady = pulseSensor.begin();

    if (pulseReady) {
        Serial.println("[PULSE] MAX30101 initialized successfully");
    } else {
        Serial.println("[PULSE] ERROR: MAX30101 not detected");
    }


    printStatus();
}


// Arduino Main Loop
void loop() {

    // Read Serial Monitor commands
    while (Serial.available() > 0) {
        char command = Serial.read();
        processCommand(command);
    }

    // Update the emergency FSM
    emergency.update();

    // MCP9808 Temperature Monitoring
    // Read temperature every 2 seconds
    // Read temperature at the configured interval
    if (millis() - lastTemperatureRead >= Config::TEMP_POLL_INTERVAL_MS) {

        lastTemperatureRead = millis();

        if (temperatureReady) {

            float temperatureC = 0.0f;

            if (temperatureSensor.readCelsius(temperatureC)) {

                //  : Store latest temperature
                latestTemperature = temperatureC;
                temperatureDataValid = true;

            } else {

                Serial.println("[TEMP] Temperature read failed");
            }
        }
    }


    // LIS2DW12 Accelerometer Monitoring
    // Read acceleration at the configured interval
    if (millis() - lastAccelRead >= Config::ACCEL_POLL_INTERVAL_MS) {

        lastAccelRead = millis();

        if (accelerometerReady) {

            // Acceleration along X, Y and Z axes in g
            float x = 0.0f;
            float y = 0.0f;
            float z = 0.0f;

            if (accelerometer.readAcceleration(x, y, z)) {

                // Store latest acceleration
                latestAccelX = x;
                latestAccelY = y;
                latestAccelZ = z;
                accelDataValid = true;

            } else {

                Serial.println("[ACCEL] Acceleration read failed");
            }
        }
    }


    // MAX30101 Photodetector Monitoring
    // Continuously collect available optical measurements
    if (pulseReady) {

        // Read the available samples from the FIFO
        bool newSample = pulseSensor.update();

        // Store latest red and IR measurements
        if (newSample) {

            latestRed = pulseSensor.getRed();
            latestIR = pulseSensor.getIR();

            pulseDataValid = true;
        }
    }


    // Print all sensor readings together with timestamp
    if (millis() - lastSensorPrint >=
        Config::SENSOR_PRINT_INTERVAL_MS) {

        lastSensorPrint = millis();

        // Timestamp in milliseconds since startup
        Serial.print("[DATA] t=");
        Serial.print(lastSensorPrint);
        Serial.print(" ms | ");

        // Temperature
        Serial.print("Temp=");

        if (temperatureDataValid) {
            Serial.print(latestTemperature, 2);
            Serial.print(" C");
        } else {
            Serial.print("N/A");
        }

        // Accelerometer
        Serial.print(" | X=");

        if (accelDataValid) {

            Serial.print(latestAccelX, 3);
            Serial.print("g Y=");
            Serial.print(latestAccelY, 3);
            Serial.print("g Z=");
            Serial.print(latestAccelZ, 3);
            Serial.print("g");

        } else {

            Serial.print("N/A Y=N/A Z=N/A");
        }

        // Photodetector
        Serial.print(" | RED=");

        if (pulseDataValid) {

            Serial.print(latestRed);
            Serial.print(" IR=");
            Serial.print(latestIR);

        } else {

            Serial.print("N/A IR=N/A");
        }

        Serial.println();
    }


    // Detect state changes
    SystemState currentState = emergency.getState();

    if (currentState != previousState) {
        Serial.print("[STATE] ");
        Serial.print(stateName(previousState));
        Serial.print(" -> ");
        Serial.println(stateName(currentState));

        previousState = currentState;
    }

    // Handle simulated transmission requests
    if (emergency.consumeSendRequest()) {
        Serial.println(
            "[SIMULATION] Emergency message requested"
        );
        Serial.println(
            "[SIMULATION] No actual RF transmission"
        );
    }

    // LED feedback for current state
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