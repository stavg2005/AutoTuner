#ifndef MOTOR_DRIVER_H
#define MOTOR_DRIVER_H

#include "TunerConfig.h"

// --- Global variables for ISR ---
volatile long encoderPos = 0;

/**
 * @brief Interrupt Service Routine for reading the encoder position.
 */
void IRAM_ATTR encoderISR() {
    // Read the state of pin B to determine rotation direction
    if (digitalRead(ENC_PIN_B) == HIGH) {
        encoderPos++;
    } else {
        encoderPos--;
    }
}

/**
 * @class MotorController
 * @brief Controls the DC motor and manages encoder-based positioning via PID.
 */
class MotorController {
private:
    const int pinCW;
    const int pinCCW;
    const int encoderPinA;
    const int encoderPinB;

    long targetPosition = 0;
    float integral = 0;
    float prevError = 0;
    
public:
    /**
     * @brief Constructor for MotorController.
     * @param p1 PWM Pin for Clockwise rotation.
     * @param p2 PWM Pin for Counter-Clockwise rotation.
     * @param ea Encoder Pin A.
     * @param eb Encoder Pin B.
     */
    MotorController(int p1, int p2, int ea, int eb) 
        : pinCW(p1), pinCCW(p2), encoderPinA(ea), encoderPinB(eb) {}

    /**
     * @brief Initializes the motor pins and the encoder interrupts.
     */
    void begin() {
        pinMode(pinCW, OUTPUT);
        pinMode(pinCCW, OUTPUT);
        
        // Configure encoder pins as INPUT_PULLUP to prevent noise
        pinMode(encoderPinA, INPUT_PULLUP);
        pinMode(encoderPinB, INPUT_PULLUP);
        
        // Attach interrupt to Pin A, triggered on RISING edge
        attachInterrupt(digitalPinToInterrupt(encoderPinA), encoderISR, RISING);
        
        stop();
    }

    /**
     * @brief Immediately stops the motor and resets the target position.
     */
    void stop() {
        analogWrite(pinCW, 0);
        analogWrite(pinCCW, 0);
        targetPosition = encoderPos; // Logical stop of the PID target
    }

    /**
     * @brief Sets a new target position relative to the current position.
     * @param tighten Boolean indicating direction (true = tighten, false = loosen).
     * @param ticksRelative The number of encoder ticks to move.
     */
    void setTargetTicks(bool tighten, int ticksRelative) {
        targetPosition = encoderPos + (tighten ? ticksRelative : -ticksRelative);
        integral = 0;  // Reset PID memory
        prevError = 0;
    }

    /**
     * @brief Updates the motor PID logic. Should be called frequently in a loop.
     * @return True if the motor has reached the target position, false otherwise.
     */
    bool updatePID() {
        long error = targetPosition - encoderPos;
        
        // Deadband for complete stop when we are close enough
        if (abs(error) <= 3) {
            stop();
            return true; // Return True signifies we reached the target
        }
        
        if (abs(error) < 20) { 
            integral += error;
        } else {
            integral = 0; 
        }
        float derivative = error - prevError;
        
        // Calculate PID equation
        float output = (PID_KP * error) + (PID_KI * integral) + (PID_KD * derivative);
        prevError = error;
        
        int pwm = abs(output);
        if (pwm > PID_MAX_PWM) pwm = PID_MAX_PWM;
        if (pwm < MOTOR_MIN_PWM) pwm = MOTOR_MIN_PWM; // Overcome static friction of the gear
        
        bool tighten = output > 0;
        int activePin = tighten ? pinCW : pinCCW;
        int otherPin  = tighten ? pinCCW : pinCW;
        
        analogWrite(otherPin, 0);
        analogWrite(activePin, pwm);
        
        return false; // Motor is still moving
    }
    
    /**
     * @brief Blocking function to move the motor a specific number of ticks.
     * @param tighten Boolean indicating direction.
     * @param targetTicks Absolute number of ticks to move.
     */
    void moveTicks(bool tighten, int targetTicks) {
        if (targetTicks < 5) return; // Deadband to prevent jitter
        
        encoderPos = 0; // Reset counter before moving
        
        int activePin = tighten ? pinCW : pinCCW;
        int otherPin  = tighten ? pinCCW : pinCW;
        int work_pwm = 100; 

        analogWrite(otherPin, 0);
        analogWrite(activePin, work_pwm);
        
        unsigned long startTime = millis();
        
        // Loop until the encoder reaches the target
        while (abs(encoderPos) < targetTicks) {
            
            // Critical safeguard: If the motor gets stuck, exit the loop after 2 seconds
            // to prevent ESP32 crash or motor burnout
            if (millis() - startTime > 2000) {
                Serial.println("   -> MOTOR STALL TIMEOUT!");
                break; 
            }
            
            delay(1); // Feed the ESP32 Watchdog
        }
        
        stop();
    }
};

#endif