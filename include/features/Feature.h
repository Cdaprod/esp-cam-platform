#pragma once

#include <Arduino.h>

class Feature {
public:
    void begin();
    void loop();

private:
    uint32_t lastTickMs_ = 0;
};
