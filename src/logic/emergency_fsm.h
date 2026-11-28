
#ifndef EMERGENCY_FSM_H
#define EMERGENCY_FSM_H

#include <Arduino.h>
#include "../../include/state_types.h"

// the overall emergency finite state machine for the system
class EmergencyFSM {
public:
    // Initialize FSM in POLLING
    void begin();

    // Update FSM timers and transitions
    void update();

    // Request an emergency
    void triggerEmergency();

    // Cancel emergency during PENDING
    bool dismissEmergency();

    // Reset for testing purposes only (removing for final product)
    void reset();

    // Get current system state
    SystemState getState() const;

    // time in milliseconds remaining in PENDING
    uint32_t getPendingTimeRemaining() const;

    // Retrieve and clear a send request
    bool consumeSendRequest();

private:
    // Current state of the FSM, private because we don't want external code to change the state directly
    SystemState currentState = SystemState::POLLING;

    uint32_t stateStartTime = 0;
    uint32_t lastSendTime = 0;

    bool sendRequested = false;

    // Internal state transition handler
    void transitionTo(SystemState newState);
};

#endif
