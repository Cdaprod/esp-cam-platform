# Adding Another ESP Camera Board

1. Add a PlatformIO environment to `platformio.ini`.
2. Define a camera-model macro in that environment.
3. Add the board's pin map to `include/CameraPins.h`.
4. Build using:

```bash
make build ENV=<environment-name>
```

5. Flash using:

```bash
make flash ENV=<environment-name> PORT=<serial-port>
```

Do not assume all ESP32 camera boards use the AI Thinker pin map.
