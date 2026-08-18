#include "services/NetworkService.h"
#include "Config.h"

#include <WiFi.h>
#include <ArduinoJson.h>

void NetworkService::begin() {
    WiFi.mode(WIFI_STA);
    WiFi.setHostname(config::kDeviceName);
    connectStation();

    const uint32_t start = millis();
    while (!connected() && millis() - start < config::kWifiConnectTimeoutMs) {
        delay(250);
        Serial.print(".");
    }
    Serial.println();

#if FALLBACK_AP_ENABLED
    if (!connected()) {
        startFallbackAp();
    }
#endif
}

void NetworkService::connectStation() {
    Serial.printf("wifi: connecting to %s\n", WIFI_SSID);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    lastRetryMs_ = millis();
}

void NetworkService::startFallbackAp() {
    if (fallbackApStarted_) {
        return;
    }

    WiFi.mode(WIFI_AP_STA);
    const bool ok = WiFi.softAP(FALLBACK_AP_SSID, FALLBACK_AP_PASSWORD);
    fallbackApStarted_ = ok;

    if (ok) {
        Serial.printf(
            "wifi: fallback AP=%s ip=%s\n",
            FALLBACK_AP_SSID,
            WiFi.softAPIP().toString().c_str()
        );
    } else {
        Serial.println("wifi: fallback AP failed");
    }
}

void NetworkService::loop() {
    if (connected()) {
        return;
    }

    const uint32_t now = millis();
    if (now - lastRetryMs_ < config::kWifiRetryIntervalMs) {
        return;
    }

    Serial.println("wifi: retrying station connection");
    WiFi.disconnect();
    connectStation();

#if FALLBACK_AP_ENABLED
    startFallbackAp();
#endif
}

bool NetworkService::connected() const {
    return WiFi.status() == WL_CONNECTED;
}

String NetworkService::ip() const {
    if (connected()) {
        return WiFi.localIP().toString();
    }

    if (fallbackApStarted_) {
        return WiFi.softAPIP().toString();
    }

    return "0.0.0.0";
}

String NetworkService::statusJson() const {
    JsonDocument doc;
    doc["connected"] = connected();
    doc["ssid"] = connected() ? WiFi.SSID() : "";
    doc["rssi"] = connected() ? WiFi.RSSI() : 0;
    doc["ip"] = ip();
    doc["fallback_ap"] = fallbackApStarted_;

    String output;
    serializeJson(doc, output);
    return output;
}
