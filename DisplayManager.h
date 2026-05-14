#ifndef DISPLAY_MANAGER_H
#define DISPLAY_MANAGER_H

#include <TFT_eSPI.h>
#include "Instruments.h" 

#define TFT_BG_COLOR TFT_BLACK
#define TFT_TEXT_COLOR TFT_WHITE
#define TFT_ACCENT_COLOR TFT_CYAN
#define TFT_SUCCESS_COLOR TFT_GREEN
#define TFT_WARNING_COLOR TFT_YELLOW
#define TFT_ERROR_COLOR TFT_RED
#define TFT_GREY 0x8410

struct ModeButton {
    int x, y, w, h;
    const char* label;
    InstrumentType returnValue;

    bool contains(int touchX, int touchY) const {
        return (touchX >= x && touchX <= (x + w) && touchY >= y && touchY <= (y + h));
    }
};

struct TuningButton {
    int x, y, w, h;
    const TuningData* tuning;

    bool contains(int touchX, int touchY) const {
        return (touchX >= x && touchX <= (x + w) && touchY >= y && touchY <= (y + h));
    }
}; // נוסף ; שהיה חסר

struct StringButton {
    int x, y, w, h;
    const StringData* stringData;

    bool contains(int touchX, int touchY) const {
        return (touchX >= x && touchX <= (x + w) && touchY >= y && touchY <= (y + h));
    }
};

struct GenericButton {
    int x, y, w, h;
    const char* label;
    bool contains(int touchX, int touchY) const {
        return (touchX >= x && touchX <= (x + w) && touchY >= y && touchY <= (y + h));
    }
};

class DisplayManager {
public:
    DisplayManager();
    void begin();
    
    void showWelcome();
    void showMenu();
    void showTuningSelection(InstrumentType currentMode); // הצגת מסך בחירת כיוון
    void showStringSelection(const TuningData* selectedTuning); // מעודכן לקבלת TuningData
    void showTuningInterface(const StringData* targetNoteData);
    
    bool checkModeTouch(InstrumentType& selectedMode);
    const TuningData* checkTuningTouch(); // בדיקת Touch לכיוון
    const StringData* checkStringTouch(InstrumentType currentMode);
    bool checkBackButtonTouch();

    void updateTuningData(float frequency, int cents, bool isTuned);
    void showStatus(const char* message, uint16_t color = TFT_TEXT_COLOR);

private:
    TFT_eSPI tft;
    int _lastCents;
    
    void drawNeedle(int cents);
    void drawModeButton(const ModeButton& btn, uint16_t bgColor);
    void drawStringButton(const StringButton& btn, uint16_t bgColor);
    void drawTuningButton(const TuningButton& btn, uint16_t bgColor);
    void drawGenericButton(const GenericButton& btn, uint16_t bgColor);
    void drawBackButton();
    
    // ניהול דינמי של כפתורים
    StringButton* _currentStringButtons;
    TuningButton* _currentTuningButtons;
    int _currentNumStringButtons;
    int _numTuningButtons;

    void generateStringButtons(const TuningData* selectedTuning); // מעודכן לקבלת TuningData
};

#endif // DISPLAY_MANAGER_H