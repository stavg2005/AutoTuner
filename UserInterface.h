#ifndef USER_INTERFACE_H
#define USER_INTERFACE_H

#include "DisplayManager.h"
#include "LEDManager.h"
#include "Instruments.h" // Import instruments module

/**
 * @enum UIState
 * @brief Represents the current visual state of the user interface.
 */
enum UIState { 
    STATE_WELCOME, 
    STATE_SELECT_MODE, 
    STATE_SELECT_TUNING, 
    STATE_SELECT_STRING, 
    STATE_TUNING, 
    STATE_TUNED 
};

/**
 * @class UserInterface
 * @brief Manages the flow and state of the user interface across display and LEDs.
 */
class UserInterface {
public:
    /**
     * @brief Constructor for UserInterface.
     * @param display Pointer to the DisplayManager instance.
     * @param led Pointer to the LEDManager instance.
     */
    UserInterface(DisplayManager *display, LEDManager *led);

    /**
     * @brief Initializes the UI components and sets the initial state.
     */
    void init();

    /**
     * @brief Main update loop for the UI. Handles touch events and state transitions.
     */
    void update(); 

    /**
     * @brief Updates the live tuning feedback on the display and LEDs.
     * @param freq Detected frequency in Hz.
     * @param cents Error in cents relative to the target frequency.
     * @param isTuned Boolean indicating if the string is within tuning tolerance.
     */
    void updateFrequency(float freq, int cents, bool isTuned);

    /**
     * @brief Checks if the UI is currently in the active tuning state.
     * @return True if actively tuning a string.
     */
    bool isTuningActive();

    /**
     * @brief Returns the UI to the string selection menu.
     */
    void returnToMenu();

    /**
     * @brief Gets the currently selected instrument mode.
     * @return The active InstrumentType.
     */
    InstrumentType getCurrentMode();

    /**
     * @brief Gets the currently selected tuning profile.
     * @return The active TuningType.
     */
    TuningType getCurrentTuning();

    /**
     * @brief Gets a pointer to the data of the currently targeted string.
     * @return Pointer to StringData or nullptr if none selected.
     */
    const StringData* getCurrentTargetString();

private:
    DisplayManager *_display;
    LEDManager *_led;

    UIState _currentState;

    const StringData* _targetString;   /**< Pointer to the currently active string data. */
    const TuningData* _currentTuning;  /**< Pointer to the chosen tuning profile. */
    InstrumentType _currentMode;       /**< The currently chosen instrument. */

    /**
     * @brief Transitions the UI to a new state and updates hardware accordingly.
     * @param newState The UIState to transition into.
     */
    void setState(UIState newState);
};

#endif // USER_INTERFACE_H