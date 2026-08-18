#include "App.h"
#include "Config.h"

App::App()
    : http_(camera_, network_) {}

void App::begin() {
    Serial.begin(config::kSerialBaud);
    delay(300);

    Serial.println();
    Serial.println("================================");
    Serial.println(" ESP Camera Platform");
    Serial.println("================================");

    camera_.begin();
    network_.begin();
    http_.begin();
    feature_.begin();
}

void App::loop() {
    network_.loop();
    http_.loop();
    feature_.loop();

    delay(1);
}
