#pragma once

#include <Arduino.h>

#if __has_include("secrets.h")
#include "secrets.h"
#else
#include "secrets.example.h"
#endif

namespace config {

inline constexpr char kDeviceName[] = "esp-cam";

inline constexpr uint32_t kSerialBaud = 115200;
inline constexpr uint32_t kWifiConnectTimeoutMs = 15000;
inline constexpr uint32_t kWifiRetryIntervalMs = 10000;

inline constexpr framesize_t kFrameSize = FRAMESIZE_VGA;
inline constexpr int kJpegQuality = 12;
inline constexpr int kFrameBufferCountWithPsram = 2;
inline constexpr int kFrameBufferCountWithoutPsram = 1;

inline constexpr int kFlashLedPin = 4;
inline constexpr bool kFlashLedActiveHigh = true;

}
