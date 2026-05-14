#ifndef MIC_DRIVER_H
#define MIC_DRIVER_H

#include "TunerConfig.h"
#include <driver/i2s.h>

/**
 * @class MicDriver
 * @brief Handles initialization and reading from the I2S microphone.
 */
class MicDriver {
public:
    int16_t samples[BLOCK_SIZE]; 

    /**
     * @brief Initializes the I2S interface for microphone reading.
     */
    void begin() {
        const i2s_config_t i2s_config = {
            .mode = i2s_mode_t(I2S_MODE_MASTER | I2S_MODE_RX),
            .sample_rate = SAMPLE_RATE,
            .bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT,
            .channel_format = I2S_CHANNEL_FMT_ONLY_LEFT, 
            .communication_format = i2s_comm_format_t(I2S_COMM_FORMAT_I2S),
            .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
            .dma_buf_count = 4,
            .dma_buf_len = 1024,
            .use_apll = true,
            .tx_desc_auto_clear = false,
            .fixed_mclk = 0
        };
        const i2s_pin_config_t pin_config = {
            .bck_io_num = I2S_SCK,
            .ws_io_num = I2S_WS,
            .data_out_num = I2S_PIN_NO_CHANGE,
            .data_in_num = I2S_SD
        };
        i2s_driver_install(I2S_PORT, &i2s_config, 0, NULL);
        i2s_set_pin(I2S_PORT, &pin_config);
        i2s_set_clk(I2S_PORT, 16000, I2S_BITS_PER_SAMPLE_16BIT, I2S_CHANNEL_MONO);
    }

    /**
     * @brief Reads a block of samples from the microphone, removes DC offset and applies gain.
     */
    void read() {
        size_t bytesRead = 0;
        i2s_read(I2S_PORT, &samples, sizeof(samples), &bytesRead, portMAX_DELAY);

        // 1. Calculate Average (DC Offset)
        long sum = 0;
        for (int i = 0; i < BLOCK_SIZE; i++) sum += samples[i];
        int16_t avg = sum / BLOCK_SIZE;

        // 2. Apply Correction + DIGITAL GAIN
        for (int i = 0; i < BLOCK_SIZE; i++) {
            int32_t val = samples[i] - avg;
            
            // Multiply signal by 3 to make it louder
            val = val * 3; 

            // Prevent crashing if it gets too loud (Clipping)
            if (val > 32767) val = 32767;
            if (val < -32768) val = -32768;

            samples[i] = (int16_t)val;
        }
    }

    /**
     * @brief Calculates the Root Mean Square (RMS) of the current sample block.
     * @return The RMS value, representing signal power.
     */
    float calculateRMS() {
        long long sum = 0;
        for (size_t i = 0; i < BLOCK_SIZE; i++) {
            sum += (long)samples[i] * samples[i];
        }
        return sqrt(sum / BLOCK_SIZE);
    }
};

#endif