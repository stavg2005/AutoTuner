#ifndef DSP_H
#define DSP_H

#include "TunerConfig.h"
#include <cmath>
#include <vector>

/**
 * @struct DetectionResult
 * @brief Holds the result of a pitch detection operation.
 */
struct DetectionResult {
    float magnitude; /**< The strength (power) of the detected frequency. */
    float frequency; /**< The detected frequency in Hz. */
};

/**
 * @struct Goertzel
 * @brief Helper structure to compute the Goertzel algorithm.
 */
struct Goertzel {
    float coeff;
    float q1 = 0.0f;
    float q2 = 0.0f;

    explicit Goertzel(float coeff_) : coeff(coeff_) {}
    
    void reset() { q1 = q2 = 0.0f; }
    
    void process(float sample) {
        float q0 = coeff * q1 - q2 + sample;
        q2 = q1;
        q1 = q0;
    }
    
    float magnitude() const {
        return std::sqrt(q1 * q1 + q2 * q2 - q1 * q2 * coeff);
    }
};

/**
 * @class PitchDetector
 * @brief Contains static methods for pitch detection using Autocorrelation and Goertzel algorithms.
 */
class PitchDetector {
public:
    /**
     * @brief Detects the primary pitch within the given audio samples.
     * 
     * Uses an autocorrelation algorithm for coarse detection and Goertzel
     * with parabolic interpolation for fine-tuning.
     * 
     * @param data Array of 16-bit audio samples.
     * @param size Number of samples in the array.
     * @param targetFreq The expected target frequency in Hz.
     * @return DetectionResult containing the detected frequency and its magnitude.
     */
    static DetectionResult detect(const int16_t* data, size_t size, float targetFreq) {
        long sum = 0;
        for (size_t i = 0; i < size; i++) sum += data[i];
        float avg = (float)sum / size;

        float coarseFreq = detectCoarsePitch(data, size, targetFreq,avg);
        
        if (coarseFreq < 50.0f || coarseFreq > 500.0f) {
            return { 0.0f, 0.0f }; 
        }

        float resolution = SAMPLE_RATE / size; 
        float startFreq = coarseFreq * 0.95f;    
        float endFreq   = coarseFreq * 1.05f;

        float maxMag = 0;
        float bestFreq = coarseFreq;

        // Perform localized Goertzel search around the coarse frequency
        for (float f = startFreq; f <= endFreq; f += resolution) {
            float mag = computeGoertzelMagnitude(data, size, avg, f);
            if (mag > maxMag) {
                maxMag = mag;
                bestFreq = f;
            }
        }

        if (maxMag < NOISE_THRESHOLD) {
            return { 0.0f, 0.0f };
        }


        return computeParabolicInterpolation(data,size,avg,bestFreq,maxMag);
    }
private:

    static DetectionResult computeParabolicInterpolation(const int16_t* data, size_t size, float dcOffset,float bestFreq,float maxMag){
        float resolution = SAMPLE_RATE / size; 
        float lowFreq  = bestFreq - resolution;
        float highFreq = bestFreq + resolution;
        float magLow  = computeGoertzelMagnitude(data, size, dcOffset, lowFreq);
        float magMid  = maxMag; 
        float magHigh = computeGoertzelMagnitude(data, size, dcOffset, highFreq);

        float denominator = magLow - 2.0f * magMid + magHigh;
        float delta = 0.0f;
        if (denominator != 0) {
            delta = 0.5f * (magLow - magHigh) / denominator;
        }

        return { magMid, bestFreq + (delta * resolution) };
    }

    /**
     * @brief Runs the Goertzel algorithm on one specific frequency.
     * 
     * Applies a Hamming Window while processing to reduce spectral leakage.
     */
    static float computeGoertzelMagnitude(const int16_t* data, size_t size, float dcOffset, float freq) {
        float w = 2.0f * PI_VAL * freq / SAMPLE_RATE;
        float coeff = 2.0f * cos(w);
        
        Goertzel g(coeff);
        
        for (size_t i = 0; i < size; ++i) {
            // Apply Hamming Window + Remove DC Offset
            float window = 0.54f - 0.46f * cos((2.0f * PI_VAL * i) / (size - 1));
            float sample = ((float)data[i] - dcOffset) * window;
            g.process(sample);
        }
        
        return g.magnitude();
    }

    /**
     * @brief Estimates the fundamental frequency using Autocorrelation.
     * 
     * Restricts the search window to +/- 30% of the target frequency for performance.
     */
    static float detectCoarsePitch(const int16_t* data, size_t size, float targetFreq,float dc_offset) {
        int minLag = SAMPLE_RATE / (targetFreq * 1.30f); 
        int maxLag = SAMPLE_RATE / (targetFreq * 0.70f);  

        long maxCorr = 0;
        int bestLag = 0;
        
        for (int lag = minLag; lag <= maxLag; lag++) {
            long corr = 0;
            for (size_t i = 0; i < size - lag; i += 2) { 
                int32_t s1 = data[i]-dc_offset ;
                int32_t s2 = data[i + lag]- dc_offset ;
                corr += (s1 * s2) >> 8; 
            }
            if (corr > maxCorr) {
                maxCorr = corr;
                bestLag = lag;
            }
        }
        if (bestLag == 0) return 0.0f;
        return SAMPLE_RATE / bestLag;
    }
};

#endif