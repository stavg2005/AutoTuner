#include "LEDManager.h"

LEDManager::LEDManager(int pin, int count) 
    : strip(count, pin, NEO_GRB + NEO_KHZ800), _ledCount(count) {}

void LEDManager::begin() {
    strip.begin();
    strip.show();
    strip.setBrightness(20); 
}

void LEDManager::showWaiting() {
        strip.clear();
        for(int i=0; i<LED_COUNT; i+=4) strip.setPixelColor(i, strip.Color(20, 0, 50));
        strip.show();;
}

void LEDManager::showSuccess() {
        for(int j=0; j<3; j++) {
            for(int i=0; i<LED_COUNT; i++) strip.setPixelColor(i, strip.Color(0, 255, 0));
            strip.show(); delay(100);
            strip.clear(); strip.show(); delay(100);
        }
}

void LEDManager::update(int cents) {
strip.clear(); 

    // --- CONFIGURATION ---
    bool invertDirection = true;
    int offset = 0;              
    
    // ---------------------

    int absCents = abs(cents);
    int centerIndex = _ledCount / 2; 
    int maxSteps = (_ledCount / 2) - 1; 
    int stepsFromCenter = 0;


    
    if (absCents <= 15) {
        
        stepsFromCenter = map(absCents, 0, 15, 0, 2);
    } else {

        int cappedCents = (absCents > 400) ? 400 : absCents;
        stepsFromCenter = map(cappedCents, 15, 400, 2, maxSteps);
    }


    int logicPos = 0;
    

    bool goRight = (cents > 0); 
    if (invertDirection) goRight = !goRight;

    if (goRight) {
        logicPos = centerIndex + stepsFromCenter;
    } else {
        logicPos = centerIndex - stepsFromCenter;
    }


    int physicalPos = (logicPos + offset) % _ledCount;
    if (physicalPos < 0) physicalPos += _ledCount;


    uint32_t color;
    if (absCents < 5) {
        color = strip.Color(0, 255, 0);   // Green (Perfect)
    } else if (cents > 0) {
        color = strip.Color(0, 0, 255);   // Blue (Sharp)
    } else {
        color = strip.Color(255, 0, 0);   // Red (Flat)
    }

    // Draw the Needle
    strip.setPixelColor(physicalPos, color);
    
    // Draw a dim white "Target" dot at the top center
    int topIndex = (centerIndex + offset) % _ledCount;
    if (physicalPos != topIndex) {
        strip.setPixelColor(topIndex, strip.Color(5, 5, 5)); 
    }

    strip.show();
}