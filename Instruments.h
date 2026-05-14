#ifndef INSTRUMENTS_H
#define INSTRUMENTS_H

#include <Arduino.h>
#include <vector>

/**
 * @enum InstrumentType
 * @brief Represents the supported instrument types.
 */
enum class InstrumentType {
    GUITAR,
    UKULELE
};

/**
 * @enum TuningType
 * @brief Represents standard and alternative tuning types.
 */
enum class TuningType {
    STANDARD,
    DROP_D,
    DADGAD,
    OPEN_G,
    OPEN_D,
    BAROQUE,
    LOW_G
};

/**
 * @enum Note
 * @brief Represents the musical notes spanning the tunings we support.
 */
enum class Note {
    C2, Cs2, D2, Ds2, E2, F2, Fs2, G2, Gs2, A2, As2, B2, 
    C3, Cs3, D3, Ds3, E3, F3, Fs3, G3, Gs3, A3, As3, B3, 
    C4, Cs4, D4, Ds4, E4, F4, Fs4, G4, Gs4, A4, As4, B4,
};

/**
 * @struct StringData
 * @brief Holds physical and acoustic data for a specific string on an instrument.
 */
struct StringData {
    Note noteEnum;           /**< The logical musical note. */
    const char* label;       /**< UI label for the note (e.g., "E2"). */
    float targetFreq;        /**< The precise target frequency in Hz. */
    float ticksPerHz;        /**< Calibration multiplier: how many motor ticks equal 1Hz of pitch change. */
    bool reverseMotor;
    /**
     * @brief Returns the label as an Arduino String.
     */
    String getTargetNoteString() const {
        return String(label);
    }
};

/**
 * @struct TuningData
 * @brief Groups a set of strings representing a full instrument tuning profile.
 */
struct TuningData {
    TuningType type;                 /**< The specific tuning variant (e.g., STANDARD, DROP_D). */
    InstrumentType instrument;       /**< The instrument this tuning applies to. */
    std::vector<StringData> strings; /**< The collection of strings for this tuning. */

    /**
     * @brief Returns a human-readable name for the tuning type.
     */
    String getTuningName() const {
        switch (type) {
            case TuningType::STANDARD: return "Standard";
            case TuningType::DROP_D:   return "Drop D";
            case TuningType::DADGAD:   return "DADGAD";
            case TuningType::OPEN_G:   return "Open G";
            case TuningType::OPEN_D:   return "Open D";
            case TuningType::BAROQUE:  return "Baroque (Eb)";
            case TuningType::LOW_G:    return "Low G";
            default:                   return "Custom";
        }
    }
};

extern const TuningData tunings[];
extern const int NUM_TUNINGS;

extern const StringData guitarStrings[];
extern const int NUM_GUITAR_STRINGS;

extern const StringData ukuleleStrings[];
extern const int NUM_UKULELE_STRINGS;

#endif // INSTRUMENTS_H