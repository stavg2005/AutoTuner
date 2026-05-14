#ifndef TELEMETRY_CLIENT_H
#define TELEMETRY_CLIENT_H

#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>

/**
 * @class TelemetryClient
 * @brief Handles Wi-Fi connectivity and HTTP telemetry data transmission.
 */
class TelemetryClient {
public:
    /**
     * @brief Connects to the predefined Wi-Fi network.
     * 
     * Blocks until connected or a maximum number of attempts is reached.
     */
    static void setupWiFi();

    /**
     * @brief Sends telemetry data to the remote server via an HTTP POST request.
     * 
     * @param instrument The type of instrument (e.g., "Guitar", "Ukulele").
     * @param note The target note being tuned (e.g., "E2", "A4").
     * @param errorCents The initial error in cents before tuning.
     * @param timeMs The time taken to tune the string in milliseconds.
     */
    static void sendTelemetryData(const String& instrument, const String& note, float errorCents, int timeMs);
};

#endif // TELEMETRY_CLIENT_H
