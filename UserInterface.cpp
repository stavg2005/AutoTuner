#include "UserInterface.h"

UserInterface::UserInterface(DisplayManager *display, LEDManager *led) {
    _display = display;
    _led = led;
    _currentState = STATE_WELCOME;
    _targetString = nullptr;
    _currentTuning = nullptr; 
    _currentMode = InstrumentType::GUITAR; 
}

void UserInterface::init() {
    _display->begin();
    _led->begin();

    setState(STATE_WELCOME);
    setState(STATE_SELECT_MODE); 
}

void UserInterface::update() {
    // --- State 1: Select Instrument Mode (Guitar / Ukulele) ---
    if (_currentState == STATE_SELECT_MODE) {
        InstrumentType touchedMode;
        if (_display->checkModeTouch(touchedMode)) { 
            _currentMode = touchedMode; 
            setState(STATE_SELECT_TUNING); // Proceed to tuning selection
            delay(300); 
        }
    }
    
    // --- State 2: Select Tuning Type (Standard, Drop D, etc.) ---
    else if (_currentState == STATE_SELECT_TUNING) {
        if (_display->checkBackButtonTouch()) {
            setState(STATE_SELECT_MODE);
            delay(300);
            return;
        }

        const TuningData* touchedTuning = _display->checkTuningTouch();
        if (touchedTuning != nullptr) {
            _currentTuning = touchedTuning;
            setState(STATE_SELECT_STRING); // Proceed to string selection
            delay(300);
        }
    }

    // --- State 3: Select Specific String ---
    else if (_currentState == STATE_SELECT_STRING) {
        if (_display->checkBackButtonTouch()) {
            setState(STATE_SELECT_TUNING);
            delay(300);
            return;
        }

        const StringData* touchedString = _display->checkStringTouch(_currentMode);
        
        if (touchedString != nullptr) {
            _targetString = touchedString; 
            setState(STATE_TUNING);      
            delay(300); 
        }
    } 

    // --- State 4: Active Tuning ---
    else if (_currentState == STATE_TUNING) {
        if (_display->checkBackButtonTouch()) {
            returnToMenu(); 
            delay(300); 
        }
    }
}

void UserInterface::setState(UIState newState) {
    _currentState = newState;

    switch (_currentState) {
    case STATE_WELCOME:
        _display->showWelcome();
        break;

    case STATE_SELECT_MODE:
        _display->showMenu(); 
        _led->showWaiting();
        break;

    case STATE_SELECT_TUNING:
        _display->showTuningSelection(_currentMode);
        _led->showWaiting();
        break;

    case STATE_SELECT_STRING:
        _display->showStringSelection(_currentTuning); 
        _led->showWaiting();
        break;

    case STATE_TUNING:
        _display->showTuningInterface(_targetString);
        _display->showStatus("Pluck string...", TFT_WHITE);
        _led->showWaiting();
        break;

    case STATE_TUNED:
        _display->showStatus("Finished!", TFT_GREEN);
        _led->showSuccess();
        break;
    }
}

void UserInterface::updateFrequency(float freq, int cents, bool isTuned) {
    if (_currentState != STATE_TUNING) return;

    _display->updateTuningData(freq, cents, isTuned);
    _led->update(cents);
}

const StringData* UserInterface::getCurrentTargetString() { 
    return _targetString; 
}

bool UserInterface::isTuningActive() {
    return _currentState == STATE_TUNING;
}

void UserInterface::returnToMenu() {
    setState(STATE_SELECT_STRING);
}

InstrumentType UserInterface::getCurrentMode() {
    return _currentMode;
}

TuningType UserInterface::getCurrentTuning() {
    if (_currentTuning != nullptr) {
        return _currentTuning->type;
    }
    return TuningType::STANDARD; // Fallback
}