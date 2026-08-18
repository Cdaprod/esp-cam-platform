#pragma once

#include <Arduino.h>
#include <WebServer.h>

class CameraService;
class NetworkService;

class HttpService {
public:
    HttpService(CameraService& camera, NetworkService& network);

    void begin();
    void loop();

private:
    void configureRoutes();
    void handleRoot();
    void handleStatus();
    void handleCapture();
    void handleStream();
    void handleLight();
    void handleReboot();
    void handleNotFound();

    CameraService& camera_;
    NetworkService& network_;
    WebServer server_{80};
};
