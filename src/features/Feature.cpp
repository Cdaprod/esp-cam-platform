#include "features/Feature.h"

void Feature::begin() {
    Serial.println("feature: example module ready");
}

void Feature::loop() {
    // Stub for future behavior.
    //
    // Keep feature-specific state and timing here rather than in main.cpp.
    // Example:
    //
    // if (millis() - lastTickMs_ >= 1000) {
    //     lastTickMs_ = millis();
    // }
}
