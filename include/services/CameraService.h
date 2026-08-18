#pragma once

#include <Arduino.h>
#include "esp_camera.h"

class CameraService {
public:
    bool begin();
    bool ready() const { return ready_; }

    camera_fb_t* capture();
    void release(camera_fb_t* frame);

    String statusJson() const;

private:
    bool ready_ = false;
};
