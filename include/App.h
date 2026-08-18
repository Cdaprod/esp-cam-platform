#pragma once

#include "services/CameraService.h"
#include "services/NetworkService.h"
#include "services/HttpService.h"
#include "features/Feature.h"

class App {
public:
    App();

    void begin();
    void loop();

private:
    CameraService camera_;
    NetworkService network_;
    HttpService http_;
    Feature feature_;
};
