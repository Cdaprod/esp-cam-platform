#include "services/HttpService.h"
#include "services/CameraService.h"
#include "services/NetworkService.h"
#include "Config.h"

#include <ArduinoJson.h>
#include <WiFi.h>

namespace {

const char kIndexHtml[] PROGMEM = R"HTML(
<!doctype html>
<html>
<head>
  <meta name="viewport" content="width=device-width,initial-scale=1">
  <title>ESP CAM</title>
  <style>
    body{font-family:system-ui;background:#111;color:#eee;margin:0;padding:20px}
    main{max-width:900px;margin:auto}
    img{width:100%;height:auto;border-radius:12px;background:#222}
    .row{display:flex;gap:8px;flex-wrap:wrap;margin:12px 0}
    button,a{background:#262626;color:#fff;border:0;border-radius:8px;padding:10px 14px;text-decoration:none}
  </style>
</head>
<body>
<main>
  <h1>ESP CAM</h1>
  <div class="row">
    <a href="/capture">Snapshot</a>
    <a href="/api/status">Status JSON</a>
    <button onclick="fetch('/api/light?on=1')">Light On</button>
    <button onclick="fetch('/api/light?on=0')">Light Off</button>
  </div>
  <img src="/stream">
</main>
</body>
</html>
)HTML";

}

HttpService::HttpService(CameraService& camera, NetworkService& network)
    : camera_(camera), network_(network) {}

void HttpService::begin() {
    pinMode(config::kFlashLedPin, OUTPUT);
    digitalWrite(
        config::kFlashLedPin,
        config::kFlashLedActiveHigh ? LOW : HIGH
    );

    configureRoutes();
    server_.begin();

    Serial.printf("http: listening at http://%s/\n", network_.ip().c_str());
}

void HttpService::loop() {
    server_.handleClient();
}

void HttpService::configureRoutes() {
    server_.on("/", HTTP_GET, [this]() { handleRoot(); });
    server_.on("/api/status", HTTP_GET, [this]() { handleStatus(); });
    server_.on("/capture", HTTP_GET, [this]() { handleCapture(); });
    server_.on("/stream", HTTP_GET, [this]() { handleStream(); });
    server_.on("/api/light", HTTP_GET, [this]() { handleLight(); });
    server_.on("/api/reboot", HTTP_POST, [this]() { handleReboot(); });
    server_.onNotFound([this]() { handleNotFound(); });
}

void HttpService::handleRoot() {
    server_.send_P(200, "text/html", kIndexHtml);
}

void HttpService::handleStatus() {
    JsonDocument doc;

    doc["device"] = config::kDeviceName;
    doc["uptime_ms"] = millis();

    JsonObject wifi = doc["wifi"].to<JsonObject>();
    wifi["connected"] = network_.connected();
    wifi["ip"] = network_.ip();
    wifi["rssi"] = WiFi.status() == WL_CONNECTED ? WiFi.RSSI() : 0;

    JsonObject camera = doc["camera"].to<JsonObject>();
    camera["ready"] = camera_.ready();
    camera["psram"] = psramFound();

    JsonObject memory = doc["memory"].to<JsonObject>();
    memory["free_heap"] = ESP.getFreeHeap();
    memory["free_psram"] = ESP.getFreePsram();

    String output;
    serializeJson(doc, output);
    server_.send(200, "application/json", output);
}

void HttpService::handleCapture() {
    camera_fb_t* frame = camera_.capture();
    if (!frame) {
        server_.send(503, "text/plain", "Camera capture failed");
        return;
    }

    server_.setContentLength(frame->len);
    server_.send(200, "image/jpeg", "");

    WiFiClient client = server_.client();
    client.write(frame->buf, frame->len);

    camera_.release(frame);
}

void HttpService::handleStream() {
    WiFiClient client = server_.client();

    client.print(
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: multipart/x-mixed-replace; boundary=frame\r\n"
        "Cache-Control: no-cache\r\n"
        "Connection: close\r\n\r\n"
    );

    while (client.connected()) {
        camera_fb_t* frame = camera_.capture();
        if (!frame) {
            delay(20);
            continue;
        }

        client.printf(
            "--frame\r\n"
            "Content-Type: image/jpeg\r\n"
            "Content-Length: %u\r\n\r\n",
            static_cast<unsigned>(frame->len)
        );
        client.write(frame->buf, frame->len);
        client.print("\r\n");

        camera_.release(frame);

        delay(1);
        yield();
    }
}

void HttpService::handleLight() {
    const bool on = server_.hasArg("on") && server_.arg("on") != "0";

    digitalWrite(
        config::kFlashLedPin,
        config::kFlashLedActiveHigh
            ? (on ? HIGH : LOW)
            : (on ? LOW : HIGH)
    );

    JsonDocument doc;
    doc["light"] = on;

    String output;
    serializeJson(doc, output);
    server_.send(200, "application/json", output);
}

void HttpService::handleReboot() {
    server_.send(200, "application/json", "{\"rebooting\":true}");
    delay(100);
    ESP.restart();
}

void HttpService::handleNotFound() {
    server_.send(404, "application/json", "{\"error\":\"not_found\"}");
}
