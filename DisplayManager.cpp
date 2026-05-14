#include "DisplayManager.h"


const ModeButton modeButtons[] = {
  {20,  130, 100, 60, "Ukulele", InstrumentType::UKULELE},
  {140, 130, 100, 60, "Guitar",  InstrumentType::GUITAR}
};
const int NUM_MODE_BTNS = 2;



const GenericButton backButton = {10, 10, 60, 30, "Back"};

DisplayManager::DisplayManager() : tft(TFT_eSPI()), _lastCents(-999), _currentStringButtons(nullptr), _currentNumStringButtons(0) {}

void DisplayManager::begin() {
  Serial.println("Initializing Display...");
  tft.init();
  tft.setRotation(1);
  uint16_t calData[5] = { 354, 3389, 447, 3217, 7 };
  tft.setTouch(calData);
  tft.fillScreen(TFT_BG_COLOR);
  Serial.println("Display Initialized.");
}


void DisplayManager::drawModeButton(const ModeButton& btn, uint16_t bgColor) {
  tft.fillRoundRect(btn.x, btn.y, btn.w, btn.h, 8, bgColor); 
  tft.setTextColor(TFT_BG_COLOR); 
  tft.drawString(btn.label, btn.x + (btn.w / 2), btn.y + (btn.h / 2));
}

void DisplayManager::drawStringButton(const StringButton& btn, uint16_t bgColor) {
  tft.fillRoundRect(btn.x, btn.y, btn.w, btn.h, 8, bgColor); 
  tft.setTextColor(TFT_BG_COLOR); 
  tft.drawString(btn.stringData->label, btn.x + (btn.w / 2), btn.y + (btn.h / 2));
}

void DisplayManager::drawTuningButton(const TuningButton& btn, uint16_t bgColor) {
    tft.fillRoundRect(btn.x, btn.y, btn.w, btn.h, 8, bgColor);
    tft.setTextColor(TFT_BG_COLOR);
    tft.setFreeFont(&FreeSans9pt7b);
    tft.setTextDatum(MC_DATUM);
    tft.drawString(btn.tuning->getTuningName(), btn.x + (btn.w / 2), btn.y + (btn.h / 2));
}

void DisplayManager::drawGenericButton(const GenericButton& btn, uint16_t bgColor) {
  tft.fillRoundRect(btn.x, btn.y, btn.w, btn.h, 8, bgColor); 
  tft.setTextColor(bgColor == TFT_ERROR_COLOR ? TFT_WHITE : TFT_BG_COLOR); 
  tft.drawString(btn.label, btn.x + (btn.w / 2), btn.y + (btn.h / 2));
}


void DisplayManager::showWelcome() {
  tft.fillScreen(TFT_BG_COLOR);
  tft.setTextDatum(MC_DATUM); 
  tft.setTextColor(TFT_ACCENT_COLOR, TFT_BG_COLOR);
  tft.setFreeFont(&FreeSansBold12pt7b);
  tft.drawString("Auto Guitar Tuner", 160, 100);
  tft.setTextColor(TFT_TEXT_COLOR, TFT_BG_COLOR);
  tft.setFreeFont(&FreeSans9pt7b); 
  tft.drawString("By Stav Granak", 160, 140);
  delay(3000); 
}

void DisplayManager::showMenu() {
  tft.fillScreen(TFT_BG_COLOR);
  tft.setTextDatum(MC_DATUM); 
  tft.setTextColor(TFT_ACCENT_COLOR, TFT_BG_COLOR);
  tft.setFreeFont(&FreeSansBold12pt7b);
  tft.drawString("Select Mode", 160, 40);

  for(int i = 0; i < NUM_MODE_BTNS; i++) {
    drawModeButton(modeButtons[i], TFT_ACCENT_COLOR);
  }
}



void DisplayManager::showTuningSelection(InstrumentType currentMode) {
    tft.fillScreen(TFT_BG_COLOR);
    drawBackButton();
    
    tft.setTextDatum(TC_DATUM);
    tft.setTextColor(TFT_ACCENT_COLOR, TFT_BG_COLOR);
    tft.setFreeFont(&FreeSansBold12pt7b);
    tft.drawString("Select Tuning", 160, 20);

    // ניקוי כפתורים קודמים אם קיימים
    if (_currentTuningButtons != nullptr) delete[] _currentTuningButtons;

    // ספירת כמה כיוונים מתאימים לכלי שנבחר
    _numTuningButtons = 0;
    for (int i = 0; i < NUM_TUNINGS; i++) {
        if (tunings[i].instrument == currentMode) _numTuningButtons++;
    }

    _currentTuningButtons = new TuningButton[_numTuningButtons];

    int startX = 20, startY = 60;
    int btnW = 130, btnH = 50;
    int gapX = 20, gapY = 15;
    int count = 0;

    for (int i = 0; i < NUM_TUNINGS; i++) {
        if (tunings[i].instrument == currentMode) {
            int col = count % 2;
            int row = count / 2;
            _currentTuningButtons[count].x = startX + (col * (btnW + gapX));
            _currentTuningButtons[count].y = startY + (row * (btnH + gapY));
            _currentTuningButtons[count].w = btnW;
            _currentTuningButtons[count].h = btnH;
            _currentTuningButtons[count].tuning = &tunings[i];
            
            drawTuningButton(_currentTuningButtons[count], TFT_ACCENT_COLOR);
            count++;
        }
    }
}

void DisplayManager::generateStringButtons(const TuningData* selectedTuning) {
    if (_currentStringButtons != nullptr) {
        delete[] _currentStringButtons; 
    }

    // מספר המיתרים נקבע לפי גודל הוקטור ב-TuningData
    _currentNumStringButtons = selectedTuning->strings.size();
    _currentStringButtons = new StringButton[_currentNumStringButtons];
    
    int startX = 20, startY = 70;
    int btnW = 80, btnH = 60;
    int gapX = 20, gapY = 20;

    for (int i = 0; i < _currentNumStringButtons; i++) {
        int col = i % 3;
        int row = i / 3;
        
        _currentStringButtons[i].x = startX + (col * (btnW + gapX));
        _currentStringButtons[i].y = startY + (row * (btnH + gapY));
        _currentStringButtons[i].w = btnW;
        _currentStringButtons[i].h = btnH;
        // לוקחים את הכתובת של המיתר מתוך הוקטור ב-TuningData
        _currentStringButtons[i].stringData = &selectedTuning->strings[i]; 
    }
}

void DisplayManager::showStringSelection(const TuningData* selectedTuning) {
    tft.fillScreen(TFT_BG_COLOR);
    drawBackButton();
    
    tft.setTextDatum(TC_DATUM);
    tft.setTextColor(TFT_TEXT_COLOR, TFT_BG_COLOR);
    tft.setFreeFont(&FreeSansBold12pt7b);
    
    String title = "Strings: " + selectedTuning->getTuningName();
    tft.drawString(title, 160, 25);

    generateStringButtons(selectedTuning);

    for(int i = 0; i < _currentNumStringButtons; i++) {
       drawStringButton(_currentStringButtons[i], TFT_ACCENT_COLOR);
    }
}

const StringData* DisplayManager::checkStringTouch(InstrumentType currentMode) {
  uint16_t x, y;
  if (tft.getTouch(&x, &y) && _currentStringButtons != nullptr) {
      for(int i = 0; i < _currentNumStringButtons; i++) {
        if (_currentStringButtons[i].contains(x, y)) {
          return _currentStringButtons[i].stringData;
        }
      }
  }
  return nullptr; 
}

bool DisplayManager::checkModeTouch(InstrumentType& selectedMode) {
  uint16_t x, y;
  if (tft.getTouch(&x, &y)) {
    for(int i = 0; i < NUM_MODE_BTNS; i++) {
      if (modeButtons[i].contains(x, y)) {
        selectedMode = modeButtons[i].returnValue;
        return true;
      }
    }
  }
  return false; 
}

const TuningData* DisplayManager::checkTuningTouch() {
    uint16_t x, y;
    if (tft.getTouch(&x, &y) && _currentTuningButtons != nullptr) {
        for (int i = 0; i < _numTuningButtons; i++) {
            if (_currentTuningButtons[i].contains(x, y)) {
                return _currentTuningButtons[i].tuning;
            }
        }
    }
    return nullptr;
}


void DisplayManager::showTuningInterface(const StringData* targetNoteData) {
  tft.fillScreen(TFT_BG_COLOR);
  _lastCents = -999; 

  drawBackButton();
  
  tft.setTextDatum(TL_DATUM);
  tft.setTextColor(TFT_GREY, TFT_BG_COLOR);
  tft.setFreeFont(&FreeSans9pt7b);
  tft.drawString("Tuning Mode", 10, 10);

  tft.setTextDatum(TC_DATUM);
  tft.setTextColor(TFT_ACCENT_COLOR, TFT_BG_COLOR);
  tft.setFreeFont(&FreeSansBold24pt7b); 
  tft.drawString(targetNoteData->label, 160, 50); 

  tft.drawLine(60, 180, 260, 180, TFT_GREY);   
  tft.drawLine(160, 170, 160, 190, TFT_WHITE); 
  tft.drawLine(110, 175, 110, 185, TFT_GREY);  
  tft.drawLine(210, 175, 210, 185, TFT_GREY);  
}

void DisplayManager::updateTuningData(float frequency, int cents, bool isTuned) {
  tft.setTextDatum(TC_DATUM);
  tft.setFreeFont(&FreeSans12pt7b);

  char freqStr[16];
  sprintf(freqStr, "%.1f Hz", frequency);
  tft.fillRect(100, 100, 120, 30, TFT_BG_COLOR);

  if (isTuned) {
    tft.setTextColor(TFT_SUCCESS_COLOR, TFT_BG_COLOR);
    tft.drawString("TUNED!", 160, 100);
  } else {
    tft.setTextColor(TFT_TEXT_COLOR, TFT_BG_COLOR);
    tft.drawString(freqStr, 160, 100);
  }

  if (abs(cents - _lastCents) > 1) {
    drawNeedle(cents);
    _lastCents = cents;
  }
}

void DisplayManager::drawNeedle(int cents) {
  tft.fillRect(60, 150, 200, 25, TFT_BG_COLOR);

  int x = 160 + (cents * 2);
  if (x < 60) x = 60;
  if (x > 260) x = 260;

  uint16_t color = TFT_RED;
  if (abs(cents) < 10) color = TFT_YELLOW;
  if (abs(cents) < 3) color = TFT_SUCCESS_COLOR;

  tft.fillTriangle(x, 178, x - 5, 160, x + 5, 160, color);
}

void DisplayManager::showStatus(const char *message, uint16_t color) {
  tft.fillRect(0, 210, 320, 30, TFT_BG_COLOR);
  tft.setTextDatum(BC_DATUM); 
  tft.setTextColor(color, TFT_BG_COLOR);
  tft.setFreeFont(&FreeSans9pt7b);
  tft.drawString(message, 160, 235);
}

void DisplayManager::drawBackButton() {
  tft.setTextDatum(MC_DATUM);
  tft.setFreeFont(&FreeSans9pt7b);
  drawGenericButton(backButton, TFT_ERROR_COLOR); 
}

bool DisplayManager::checkBackButtonTouch() {
  uint16_t x, y;
  if (tft.getTouch(&x, &y)) {
    return backButton.contains(x, y); 
  }
  return false;
}