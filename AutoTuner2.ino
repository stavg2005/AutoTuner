#include "DSP.h"
#include "MicDriver.h"
#include "MotorDriver.h"
#include "TunerConfig.h"
#include "UserInterface.h"
#include "Instruments.h" 
#include "TelemetryClient.h"
#include <Arduino.h>

// --- Global Hardware and Driver Instances ---
MotorController motor(MOTOR_PIN_CW, MOTOR_PIN_CCW, ENC_PIN_A, ENC_PIN_B);
MicDriver mic;
DisplayManager display;
LEDManager led(LED_PIN, LED_COUNT);
UserInterface ui(&display, &led);

// --- State and Timing Variables ---
enum TunerState {
  STATE_WAIT,
  STATE_ANALYZE,
  STATE_MOVING,
  STATE_ACTION,
  STATE_SUCCESS,
  STATE_COOLDOWN
};

TunerState currentState = STATE_WAIT;
DetectionResult lastResult;

unsigned long moveStartTimeMs = 0;
unsigned long currentTuningStartTimeMs = 0; 
float initialTuningErrorCents = 0.0f;
bool lastActionWasTighten = true;

// --- Multicore Synchronization Variables ---
SemaphoreHandle_t dspMutex;
TaskHandle_t DSPTaskHandle;

/**
 * @struct SharedDSPData
 * @brief Data structure shared between Core 0 (DSP) and Core 1 (UI/Motor).
 */
struct SharedDSPData {
    bool isTuningActive;  // Tells Core 0 if it should bother calculating
    float targetFreq;     // Core 1 tells Core 0 what to look for
    float rms;            // Core 0 reports the volume (for STATE_WAIT)
    float detectedFreq;   // Core 0 reports the found pitch
    float magnitude;      // Core 0 reports the signal strength
    bool newResultReady;  // Flag to tell Core 1 fresh data is waiting
};

SharedDSPData sharedData = {false, 0.0f, 0.0f, 0.0f, 0.0f, false};

// --- Function Prototypes ---
void handleWaitState(float targetFreq, float activeMagThreshold);
void handleActionState(float targetFreq, float currentTicksPerHz, const StringData* currentString);
void handleMovingState();
void handleSuccessState(const StringData* currentString, bool isUkulele, float targetFreq);
void handleCooldownState();
void abortTuning();

/**
 * @brief Core 0 Task: Handles microphone reading and DSP calculations.
 * 
 * This task runs continuously on Core 0, reading from the mic and 
 * optionally running pitch detection algorithms if tuning is active.
 * 
 * @param pvParameters FreeRTOS task parameters (unused).
 */
void dspCoreTask(void * pvParameters) {
    for (;;) {
        // 1. Read the microphone (DMA handles this efficiently)
        mic.read();

        // 2. Safely read instructions from Core 1
        bool active = false;
        float currentTarget = 0.0f;
        
        xSemaphoreTake(dspMutex, portMAX_DELAY);
        active = sharedData.isTuningActive;
        currentTarget = sharedData.targetFreq;
        xSemaphoreGive(dspMutex);

        // 3. Process the audio
        float currentRms = mic.calculateRMS();
        DetectionResult res = {0.0f, 0.0f};

        if (active && currentTarget > 0.0f) {
            // Only run the heavy Goertzel math if we are actively tuning
            res = PitchDetector::detect(mic.samples, BLOCK_SIZE, currentTarget);
        }

        // 4. Safely write results back to Core 1
        xSemaphoreTake(dspMutex, portMAX_DELAY);
        sharedData.rms = currentRms;
        if (active) {
            sharedData.detectedFreq = res.frequency;
            sharedData.magnitude = res.magnitude;
            sharedData.newResultReady = true;
        }
        xSemaphoreGive(dspMutex);

        // Feed the FreeRTOS watchdog timer to prevent crashes
        vTaskDelay(5 / portTICK_PERIOD_MS); 
    }
}

/**
 * @brief System Initialization
 */
void setup() {
  Serial.begin(115200);
  TelemetryClient::setupWiFi();
  
  motor.begin();
  mic.begin();
  ui.init();

  // Create the Mutex
  dspMutex = xSemaphoreCreateMutex();
  
  // Pin the DSP Task to Core 0
  // Parameters: Function, Name, Stack Size, Param, Priority, Handle, Core ID
  xTaskCreatePinnedToCore(
      dspCoreTask,   
      "DSP_Task",    
      10000,         
      NULL,          
      1,             
      &DSPTaskHandle,
      0);            

  Serial.println("System Ready - AutoTuner (Dual Core Mode)");
}

/**
 * @brief Main Loop: Handles UI updates and Tuner State Machine on Core 1.
 */
void loop() {
  ui.update();
  bool currentTuningActive = ui.isTuningActive();
  if (!ui.isTuningActive()) {
    abortTuning();
    return;
  }

  const StringData* currentString = ui.getCurrentTargetString();
  if (currentString == nullptr) return; 

  bool isUkulele = (ui.getCurrentMode() == InstrumentType::UKULELE);
  float targetFreq = currentString->targetFreq;

    static float prevTargetFreq = -1.0f;
  static bool prevTuningActive = false;

if (targetFreq != prevTargetFreq || currentTuningActive != prevTuningActive) {
      
    
      xSemaphoreTake(dspMutex, portMAX_DELAY);
      sharedData.isTuningActive = currentTuningActive;
      sharedData.targetFreq = targetFreq;
      xSemaphoreGive(dspMutex);

    
      prevTargetFreq = targetFreq;
      prevTuningActive = currentTuningActive;
      
    
      Serial.printf("DSP Core Updated: Target = %.2f Hz\n", targetFreq);
}

  float activeMagThreshold = isUkulele ? HUM_NOISE_THRESHOLD_UKULELE : HUM_NOISE_THRESHOLD_GUITAR; 

  
  switch (currentState) {
    case STATE_WAIT:
      handleWaitState(targetFreq, activeMagThreshold);
      break;

    case STATE_ACTION:
      handleActionState(targetFreq, currentString->ticksPerHz, currentString);
      break;

    case STATE_MOVING:
      handleMovingState();
      break;

    case STATE_SUCCESS:
      handleSuccessState(currentString, isUkulele, targetFreq);
      break;

    case STATE_COOLDOWN:
      handleCooldownState() ;
      break;

    default:
      break;
  }
}

// --- State Machine Handlers ---

/**
 * @brief Handles aborting the tuning process and resetting state.
 */
void abortTuning() {
    if (currentState != STATE_WAIT) {
      motor.stop();
      currentState = STATE_WAIT;
      currentTuningStartTimeMs = 0; 
      initialTuningErrorCents = 0.0f;
      Serial.println("Tuning aborted by user. Motor stopped.");
    }
    
    // Tell Core 0 to stop doing heavy math
    xSemaphoreTake(dspMutex, portMAX_DELAY);
    sharedData.isTuningActive = false;
    xSemaphoreGive(dspMutex);
}

/**
 * @brief Handles the WAIT state, listening for a valid pluck.
 */
void handleWaitState(float targetFreq, float activeMagThreshold) {
    // Safely check the latest magnitude and frequency from Core 0
    float mag = 0.0f;
    float freq = 0.0f;
    bool hasNewData = false;
    
    xSemaphoreTake(dspMutex, portMAX_DELAY);
    mag = sharedData.magnitude;
    freq = sharedData.detectedFreq;
    // Clear the flag so we don't react to this same pluck twice
    sharedData.newResultReady = false; 
    hasNewData = true;
    xSemaphoreGive(dspMutex);

    if (!hasNewData) {
        return; 
    }

    // THE NOISE GATE: Only trigger if the signal is massive (a real pluck)
    if (mag > activeMagThreshold) { 
        Serial.printf(">>> Valid Pluck Detected! Freq: %.1f Hz, Mag: %.1f\n", freq, mag);
      
        if (currentTuningStartTimeMs == 0) {
            currentTuningStartTimeMs = millis();
        }

        // Check for harmonic traps or ghost frequencies
        if (freq < (targetFreq * 0.7f) || freq > (targetFreq * 1.3f)) {
            Serial.printf("   -> Ignored: Strongest freq (%.1f) out of target range.\n", freq);
            return; // Stay in WAIT and listen again
        }

        lastResult.frequency = freq;
        float cents = 1200.0 * log2(lastResult.frequency / targetFreq);
        int displayCents = (int)(cents);          
        bool isTuned = abs(cents) < FREQ_CENTS_TOLERANCE;

        if (initialTuningErrorCents == 0.0f && !isTuned) {
            initialTuningErrorCents = cents;
        }
      
        if (abs(cents) > FREQ_CENTS_OUT_OF_RANGE) {
            Serial.printf("   -> ERROR: Frequency out of range! (%.1f Hz). Cents: %.1f\n", lastResult.frequency, cents);
            display.showStatus("Out of Range!", TFT_ERROR_COLOR);
            return; // Stay in WAIT
        }

        ui.updateFrequency(lastResult.frequency, displayCents, isTuned);

        if (isTuned) {
            currentState = STATE_SUCCESS;
        } else {
            currentState = STATE_ACTION; // Go directly to moving the motor
        }
    }
}

/**
 * @brief Handles calculating and applying motor movement.
 */
void handleActionState(float targetFreq, float currentTicksPerHz, const StringData* currentString) {
    float errorHz = targetFreq - lastResult.frequency;
    bool logicalTighten = (lastResult.frequency < targetFreq);
    bool physicalTightenCommand = logicalTighten ^ currentString->reverseMotor;
    int ticksToMove = 0;
    
    if (logicalTighten) {
        // Normal operation: The string is flat, tighten it up to the target.
        ticksToMove = constrain(abs(errorHz) * currentTicksPerHz, MOTOR_MIN_TICKS, MOTOR_MAX_TICKS);

        if (!lastActionWasTighten) {
            ticksToMove += 80; // Add "empty" steps to catch the gear (backlash compensation)
            Serial.println("   -> Applying Backlash Compensation (+80 Ticks)");
        }

        Serial.printf("Error: %.2f Hz | String: %s | Motor: Tighten (%d Ticks)\n", 
                      errorHz, currentString->label, ticksToMove);
    } else {
        // BACKLASH FIX: The string is sharp. We need to loosen.
        // We add an artificial 5.0 Hz drop. This guarantees the string will 
        // fall below the target frequency, forcing a 'Tighten' action on the next pluck.
        float dropHz = abs(errorHz) + 5.0f; 
        ticksToMove = constrain(dropHz * currentTicksPerHz, MOTOR_MIN_TICKS, MOTOR_MAX_TICKS);
        Serial.printf("Error: %.2f Hz | String: %s | Motor: Loosen w/ Backlash Fix (%d Ticks)\n", 
                      errorHz, currentString->label, ticksToMove);
    }
    
    lastActionWasTighten = logicalTighten;            
    motor.setTargetTicks(physicalTightenCommand, ticksToMove);
    moveStartTimeMs = millis();
    currentState = STATE_MOVING;
}

/**
 * @brief Handles waiting for the motor to reach its target position.
 */
void handleMovingState() {
    bool reachedTarget = motor.updatePID();
    if (reachedTarget || (millis() - moveStartTimeMs > 2000)) {
        motor.stop();
        currentState = STATE_COOLDOWN;
    }
    ui.update();
}

/**
 * @brief Handles a successful tuning event and sends telemetry.
 */
void handleSuccessState(const StringData* currentString, bool isUkulele, float targetFreq) {
    ui.updateFrequency(targetFreq, 0, true);
    motor.stop();

    int timeTakenMs = 0;
    if (currentTuningStartTimeMs > 0) {
        timeTakenMs = millis() - currentTuningStartTimeMs;
    }
    
    String instrumentName = isUkulele ? "Ukulele" : "Guitar";
    String targetNote = currentString->getTargetNoteString();
    
    // Send telemetry via the extracted TelemetryClient
    TelemetryClient::sendTelemetryData(instrumentName, targetNote, initialTuningErrorCents, timeTakenMs);
    
    // Reset variables for the next string
    currentTuningStartTimeMs = 0;
    initialTuningErrorCents = 0.0f;

    delay(3000); 
    ui.returnToMenu();
    currentState = STATE_WAIT;
}

/**
 * @brief Handles a short cooldown period before accepting new plucks.
 */
void handleCooldownState() {
    long t = millis();
    while (millis() - t < 1000) {
      mic.read();
      ui.update();
    }
    currentState = STATE_WAIT;
}