#include "TelemetryClient.h"

// --- Network Configuration ---
const char* ssid = "Biyalik-Teachers";          // WiFi SSID
const char* password = "Biyalik-2018";      // WiFi Password
const char* serverUrl = "http://192.168.25.218:3001/api/telemetry"; // Telemetry API Endpoint

void TelemetryClient::setupWiFi() {
    Serial.print("Connecting to Wi-Fi");
    WiFi.begin(ssid, password);

    // Wait until connected (limited attempts to avoid infinite blocking)
    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 20) {
        delay(500);
        Serial.print(".");
        attempts++;
    }

    if (WiFi.status() == WL_CONNECTED) {
        Serial.println("\nWiFi Connected! IP Address: ");
        Serial.println(WiFi.localIP());
    } else {
        Serial.println("\nWiFi Connection Failed.");
    }
}

void TelemetryClient::sendTelemetryData(const String& instrument, const String& note, float errorCents, int timeMs) {
    
    if (WiFi.status() == WL_CONNECTED) {
        HTTPClient http;
        
        
        http.begin(serverUrl);
        
       
        http.addHeader("Content-Type", "application/json");

       
        String jsonPayload = "{";
        jsonPayload += "\"instrument\":\"" + instrument + "\",";
        jsonPayload += "\"string_note\":\"" + note + "\",";
        jsonPayload += "\"initial_error\":" + String(errorCents) + ",";
        jsonPayload += "\"time_taken_ms\":" + String(timeMs);
        jsonPayload += "}";

        Serial.println("Sending to API: " + jsonPayload);

        
        int httpResponseCode = http.POST(jsonPayload);

        if (httpResponseCode > 0) {
            Serial.printf("HTTP Response code: %d\n", httpResponseCode);
        } else {
            Serial.printf("HTTP Request failed, Error: %s\n", http.errorToString(httpResponseCode).c_str());
        }
        
        
        http.end();
    } else {
        Serial.println("Error in WiFi connection, cannot send telemetry.");
    }
}
