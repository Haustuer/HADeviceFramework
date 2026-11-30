# HA Device Framework

A PlatformIO private library for ESP8266 and ESP32 Home Assistant devices. It provides:

- Wi-Fi provisioning through WiFiManager
- A configuration portal for device name and MQTT broker, username, and password
- Validated EEPROM persistence compatible with Crystalised's existing settings
- mDNS registration and configuration URLs
- ArduinoHA connection lifecycle with automatic reconnection

The framework automatically publishes an **mDNS Name** sensor (`mdns_name`) that reports the device's `.local` hostname. It is updated each time the MQTT connection is established.

Project-specific entities, hardware control, and web controls remain in the application.

## Use from another PlatformIO project

For a checkout beside an application, point PlatformIO at the local `lib` directory:

```ini
lib_deps =
    https://github.com/Haustuer/HADeviceFramework.git
```

Initialise before `begin()`, then call `loop()` every iteration:

```cpp
ha_device::Framework framework(deviceInfo);

// Optional — call these before begin():
framework.setDebugStream(&Serial);           // defaults to Serial; pass nullptr to silence
framework.registerAppData(&appState, sizeof(appState)); // load/save custom EEPROM data
framework.addMdnsService("_myapp", "_tcp", 1234);
framework.setWebServerCallback([]() { /* add extra web portal routes */ });

framework.begin();  // blocks until Wi-Fi connects or the portal times out

// In loop():
framework.loop();
framework.saveAppData();  // call whenever appState changes
```

Access ArduinoHA entities through `framework.device()` and `framework.mqtt()`.

`registerAppData` ties a struct to EEPROM. The framework loads it in `begin()` (checksum-validated) and writes it back whenever `saveAppData()` is called.

Call `framework.resetConfiguration()` to wipe MQTT credentials, the device name, and Wi-Fi settings.

## Examples

| Example | Description |
|---------|-------------|
| [`examples/lamp`](examples/lamp/) | NeoPixel lamp via `HALight` with brightness and RGB color, on D2 (ESP8266) or GPIO 4 (ESP32) |
| [`examples/aht_sensor`](examples/aht_sensor/) | Temperature and humidity via `HASensorNumber`, reads an AHT10/AHT20 over I2C every 10 s |
