#include <Adafruit_NeoPixel.h>
#include <Arduino.h>
#include <HADeviceFramework.h>

#if defined(ESP8266)
static constexpr uint8_t kNeoPin = D6;
#elif defined(ESP32)
static constexpr uint8_t kNeoPin = 4;
#endif
static constexpr uint8_t kNeoCount = 1;

static const ha_device::DeviceInfo kDeviceInfo{
    "lamp",             // device name prefix
    "Acme",             // manufacturer
    "Smart Lamp",       // model
    "1.0.0",            // software version
    "Lamp-Setup",       // Wi-Fi configuration AP name
    "ha.mqtt.home.arpa" // default MQTT broker
};

ha_device::Framework framework(kDeviceInfo);
HALight lamp("lamp", HALight::Features::Brightness | HALight::Features::RGBColor);
Adafruit_NeoPixel pixels(kNeoCount, kNeoPin, NEO_GRB + NEO_KHZ800);

static void applyState() {
    if (!lamp.getCurrentState()) {
        pixels.clear();
    } else {
        const HALight::RGBColor color = lamp.getCurrentRGBColor();
        const uint8_t b = lamp.getCurrentBrightness();
        pixels.setPixelColor(0, pixels.Color(
            color.red   * b / 255,
            color.green * b / 255,
            color.blue  * b / 255
        ));
    }
    pixels.show();
}

static void onLampState(bool state, HALight* sender) {
    sender->setState(state);
    applyState();
}

static void onLampBrightness(uint8_t brightness, HALight* sender) {
    sender->setBrightness(brightness);
    applyState();
}

static void onLampColor(HALight::RGBColor color, HALight* sender) {
    sender->setRGBColor(color);
    applyState();
}

void setup() {
    Serial.begin(115200);

    pixels.begin();
    pixels.setBrightness(255);
    pixels.clear();
    pixels.show();

    framework.setDebugStream(&Serial);

    lamp.setName("Lamp");
    lamp.setCurrentRGBColor({255, 255, 255});
    lamp.onStateCommand(onLampState);
    lamp.onBrightnessCommand(onLampBrightness);
    lamp.onRGBColorCommand(onLampColor);

    framework.begin();
}

void loop() {
    framework.loop();
}
