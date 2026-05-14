#ifndef LED_MANAGER_H
#define LED_MANAGER_H

#include <Adafruit_NeoPixel.h>
#include "TunerConfig.h" // Ensure this file exists and has LED_PIN/LED_COUNT

class LEDManager {
public:
    Adafruit_NeoPixel strip;

    // logic from RingLightVisualizer
    LEDManager(int pin, int count); // Constructor adapted to match .cpp

    void begin();
    void showWaiting();
    void showSuccess();
    void update(int cents);

private:
    int _ledCount;
};

#endif // LED_MANAGER_H