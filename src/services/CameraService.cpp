#include "services/CameraService.h"
#include "CameraPins.h"
#include "Config.h"

#include <ArduinoJson.h>

bool CameraService::begin() {
    camera_config_t cameraConfig{};

    cameraConfig.ledc_channel = LEDC_CHANNEL_0;
    cameraConfig.ledc_timer = LEDC_TIMER_0;

    cameraConfig.pin_d0 = CAM_PIN_Y2;
    cameraConfig.pin_d1 = CAM_PIN_Y3;
    cameraConfig.pin_d2 = CAM_PIN_Y4;
    cameraConfig.pin_d3 = CAM_PIN_Y5;
    cameraConfig.pin_d4 = CAM_PIN_Y6;
    cameraConfig.pin_d5 = CAM_PIN_Y7;
    cameraConfig.pin_d6 = CAM_PIN_Y8;
    cameraConfig.pin_d7 = CAM_PIN_Y9;

    cameraConfig.pin_xclk = CAM_PIN_XCLK;
    cameraConfig.pin_pclk = CAM_PIN_PCLK;
    cameraConfig.pin_vsync = CAM_PIN_VSYNC;
    cameraConfig.pin_href = CAM_PIN_HREF;
    cameraConfig.pin_sscb_sda = CAM_PIN_SIOD;
    cameraConfig.pin_sscb_scl = CAM_PIN_SIOC;
    cameraConfig.pin_pwdn = CAM_PIN_PWDN;
    cameraConfig.pin_reset = CAM_PIN_RESET;

    cameraConfig.xclk_freq_hz = 20000000;
    cameraConfig.pixel_format = PIXFORMAT_JPEG;
    cameraConfig.frame_size = config::kFrameSize;
    cameraConfig.jpeg_quality = config::kJpegQuality;

    if (psramFound()) {
        cameraConfig.fb_count = config::kFrameBufferCountWithPsram;
        cameraConfig.grab_mode = CAMERA_GRAB_LATEST;
        cameraConfig.fb_location = CAMERA_FB_IN_PSRAM;
    } else {
        cameraConfig.fb_count = config::kFrameBufferCountWithoutPsram;
        cameraConfig.grab_mode = CAMERA_GRAB_WHEN_EMPTY;
        cameraConfig.fb_location = CAMERA_FB_IN_DRAM;
    }

    const esp_err_t err = esp_camera_init(&cameraConfig);
    if (err != ESP_OK) {
        Serial.printf("camera: init failed: 0x%x\n", err);
        ready_ = false;
        return false;
    }

    sensor_t* sensor = esp_camera_sensor_get();
    if (sensor) {
        sensor->set_framesize(sensor, config::kFrameSize);
    }

    ready_ = true;
    Serial.printf(
        "camera: ready psram=%s fb_count=%d\n",
        psramFound() ? "yes" : "no",
        cameraConfig.fb_count
    );

    return true;
}

camera_fb_t* CameraService::capture() {
    if (!ready_) {
        return nullptr;
    }

    return esp_camera_fb_get();
}

void CameraService::release(camera_fb_t* frame) {
    if (frame) {
        esp_camera_fb_return(frame);
    }
}

String CameraService::statusJson() const {
    JsonDocument doc;
    doc["ready"] = ready_;
    doc["psram"] = psramFound();
    doc["free_heap"] = ESP.getFreeHeap();
    doc["free_psram"] = ESP.getFreePsram();

    String output;
    serializeJson(doc, output);
    return output;
}
