# Adding Features

The project treats `App` as the composition root.

Do not put new behavior directly into `main.cpp`.

Recommended module layout:

```text
include/features/MotionDetector.h
src/features/MotionDetector.cpp
```

Example interface:

```cpp
#pragma once

class MotionDetector {
public:
    void begin();
    void loop();
};
```

Then register it in `App.h` and call:

```cpp
motion_.begin();
motion_.loop();
```

For features requiring the camera, prefer constructor injection:

```cpp
class MotionDetector {
public:
    explicit MotionDetector(CameraService& camera);
};
```

This makes modules testable and avoids global state.

Good candidates for separate services:

- storage
- telemetry
- OTA
- authentication
- time synchronization
- MQTT
- uploads
- config persistence
- web UI
- sensors
