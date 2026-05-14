#include "Instruments.h"

// --- Base String Definitions ---

const StringData guitarStrings[] = {
    {Note::E2, "E2", 82.41,  10.0f,false}, // Thick string, requires more motor movement per Hz
    {Note::A2, "A2", 110.00, 8.0f,false},
    {Note::D3, "D3", 146.83, 7.0f,false},
    {Note::G3, "G3", 196.00, 6.0f,true},
    {Note::B3, "B3", 246.94, 5.0f,true},
    {Note::E4, "E4", 329.63, 4.0f,true}   // Thin steel string, highly sensitive
};
const int NUM_GUITAR_STRINGS = sizeof(guitarStrings) / sizeof(guitarStrings[0]);

const StringData ukuleleStrings[] = {
    {Note::G4, "G4", 392.00, 6.0f,false},
    {Note::C4, "C4", 261.63, 4.0f,false},  // Thickest string on a standard Ukulele
    {Note::E4, "E4", 329.63, 6.0f,true},  
    {Note::A4, "A4", 440.00, 6.0f,true}   
};
const int NUM_UKULELE_STRINGS = sizeof(ukuleleStrings) / sizeof(ukuleleStrings[0]);


// --- Tuning Configurations ---

const TuningData tunings[] = {
    // --- GUITAR TUNINGS ---
    {
        TuningType::STANDARD, InstrumentType::GUITAR,
        {{Note::E2, "E2", 82.41, 10.0f}, {Note::A2, "A2", 110.00, 8.0f}, {Note::D3, "D3", 146.83, 7.0f}, 
         {Note::G3, "G3", 196.00, 6.0f}, {Note::B3, "B3", 246.94, 5.0f}, {Note::E4, "E4", 329.63, 4.0f}}
    },
    {
        TuningType::DROP_D, InstrumentType::GUITAR,
        {{Note::D2, "D2", 73.42, 12.0f}, // D2 rests very low, string is slack, thus needs more movement
         {Note::A2, "A2", 110.00, 8.0f}, {Note::D3, "D3", 146.83, 7.0f}, 
         {Note::G3, "G3", 196.00, 6.0f}, {Note::B3, "B3", 246.94, 5.0f}, {Note::E4, "E4", 329.63, 4.0f}}
    },
    {
        TuningType::DADGAD, InstrumentType::GUITAR,
        {{Note::D2, "D2", 73.42, 12.0f}, {Note::A2, "A2", 110.00, 8.0f}, {Note::D3, "D3", 146.83, 7.0f}, 
         {Note::G3, "G3", 196.00, 6.0f}, {Note::A3, "A3", 220.00, 7.0f}, {Note::D4, "D4", 293.66, 5.0f}}
    },
    {
        TuningType::BAROQUE, InstrumentType::GUITAR, // All strings drop half a step
        {{Note::Ds2, "Eb2", 77.78, 10.0f}, {Note::Gs2, "Ab2", 103.83, 8.0f}, {Note::Cs3, "Db3", 138.59, 7.0f}, 
         {Note::Fs3, "Gb3", 185.00, 6.0f}, {Note::As3, "Bb3", 233.08, 5.0f}, {Note::Ds4, "Eb4", 311.13, 4.0f}}
    },

    // --- UKULELE TUNINGS ---
    {
        TuningType::STANDARD, InstrumentType::UKULELE, // High-G Standard
        {{Note::G4, "G4", 392.00, 6.0f}, {Note::C4, "C4", 261.63, 7.0f}, 
         {Note::E4, "E4", 329.63, 6.0f}, {Note::A4, "A4", 440.00, 6.0f}}
    },
    {
        TuningType::LOW_G, InstrumentType::UKULELE, // Low-G Tuning (Thicker, slacker G string)
        {{Note::G3, "G3", 196.00, 8.0f}, {Note::C4, "C4", 261.63, 7.0f}, 
         {Note::E4, "E4", 329.63, 6.0f}, {Note::A4, "A4", 440.00, 6.0f}}
    },
    {
        TuningType::DROP_D, InstrumentType::UKULELE, // D-Tuning (Soprano)
        {{Note::A4, "A4", 440.00, 6.0f}, {Note::D4, "D4", 293.66, 7.0f}, 
         {Note::Fs4, "F#4", 369.99, 6.0f}, {Note::B4, "B4", 493.88, 4.5f}} // B4 practically computed as 4.5 in log
    }
};

const int NUM_TUNINGS = sizeof(tunings) / sizeof(tunings[0]);