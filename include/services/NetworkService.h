#pragma once

#include <Arduino.h>

class NetworkService {
public:
    void begin();
    void loop();

    bool connected() const;
    String ip() const;
    String statusJson() const;

private:
    void connectStation();
    void startFallbackAp();

    uint32_t lastRetryMs_ = 0;
    bool fallbackApStarted_ = false;
};
