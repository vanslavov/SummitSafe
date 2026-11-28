
#include "emergency_fsm.h"
#include "../../include/config.h"

// Initialize FSM
void EmergencyFSM::begin() {
    currentState = SystemState::POLLING;
    stateStartTime = millis(); // this returns the number of milliseconds since the program started
    lastSendTime = 0;
    sendRequested = false;
}

// Run every loop iteration
// most important function! handles state transitions and timers
void EmergencyFSM::update() {
    const uint32_t now = millis();

    switch (currentState) {

        case SystemState::POLLING: // if in POLLING, do nothing until an emergency is triggered
            // Await manual or automatic trigger
            break;

        case SystemState::PENDING: // if in PENDING, check if timeout has elapsed
            if (now - stateStartTime >=
                Config::PENDING_TIMEOUT_MS) {

                transitionTo(SystemState::SENDING);
            }
            break;

        case SystemState::SENDING: // if in SENDING, check if it's time to send again
            if (now - lastSendTime >=
                Config::SEND_INTERVAL_MS) {

                lastSendTime = now;
                sendRequested = true;
            }
            break;
    }
}

// Trigger emergency from POLLING
void EmergencyFSM::triggerEmergency() {
    if (currentState == SystemState::POLLING) {
        transitionTo(SystemState::PENDING);
    }
}

// Cancel only during PENDING
bool EmergencyFSM::dismissEmergency() {
    if (currentState != SystemState::PENDING) {
        return false; // returns a bool indicating whether the dismissal was successful
    }

    transitionTo(SystemState::POLLING);
    return true;
}

// Development reset, forces FSM back to POLLING
void EmergencyFSM::reset() {
    transitionTo(SystemState::POLLING);
}

// Return current state
SystemState EmergencyFSM::getState() const { // returns the current state of the FSM, function returns  SystemState enum value
    return currentState;
}

// Calculating the pending time remaining in ms
uint32_t EmergencyFSM::getPendingTimeRemaining() const {
    if (currentState != SystemState::PENDING) {
        return 0;
    }

    const uint32_t elapsed = millis() - stateStartTime; // i.e. 120,000 - 30,000 (device entered pending 30s ago)= 90,000 ms remaining

    if (elapsed >= Config::PENDING_TIMEOUT_MS) {
        return 0;
    }

    return Config::PENDING_TIMEOUT_MS - elapsed;
}

// Retrieve and clear transmission request
bool EmergencyFSM::consumeSendRequest() {
    const bool result = sendRequested;
    sendRequested = false;
    return result;
}

// Internal state changer
void EmergencyFSM::transitionTo(SystemState newState) {
    currentState = newState;
    stateStartTime = millis();
    sendRequested = false;

    if (newState == SystemState::SENDING) {
        lastSendTime = stateStartTime;

        // Request the first send immediately
        sendRequested = true;
    }
}
