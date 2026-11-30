#include <Arduino.h>
#include <HADeviceFramework.h>

#if defined(ESP8266)
static constexpr uint8_t kLampPin = D1;
static constexpr uint16_t kPwmMax = 1023;
#elif defined(ESP32)
static constexpr uint8_t kLampPin = 5;
static constexpr uint16_t kPwmMax = 255;
#endif

static const ha_device::DeviceInfo kDeviceInfo{
    "lamp",             // device name prefix
    "Acme",             // manufacturer
    "Smart Lamp",       // model
    "1.0.0",            // software version
    "Lamp-Setup",       // Wi-Fi configuration AP name
    "ha.mqtt.home.arpa" // default MQTT broker
};

ha_device::Framework framework(kDeviceInfo);
HALight lamp("lamp");

static void applyBrightness(bool on, uint8_t brightness) {
    analogWrite(kLampPin, on ? map(brightness, 0, 255, 0, kPwmMax) : 0);
}

static void onLampState(bool state, HALight* sender) {
    applyBrightness(state, sender->getCurrentBrightness());
    sender->setState(state);
}

static void onLampBrightness(uint8_t brightness, HALight* sender) {
    applyBrightness(sender->getCurrentState(), brightness);
    sender->setBrightness(brightness);
}

void setup() {
    Serial.begin(115200);
    pinMode(kLampPin, OUTPUT);

    framework.setDebugStream(&Serial);

    lamp.setName("Lamp");
    lamp.onStateCommand(onLampState);
    lamp.onBrightnessCommand(onLampBrightness);

    framework.begin();
}

void loop() {
    framework.loop();
}
