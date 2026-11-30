#include <Adafruit_AHTX0.h>
#include <Arduino.h>
#include <HADeviceFramework.h>

static constexpr unsigned long kReadIntervalMs = 10000;

static const ha_device::DeviceInfo kDeviceInfo{
    "aht",                  // device name prefix
    "Acme",                 // manufacturer
    "AHT Sensor",           // model
    "1.0.0",                // software version
    "AHT-Setup",            // Wi-Fi configuration AP name
    "ha.mqtt.home.arpa"     // default MQTT broker
};

ha_device::Framework framework(kDeviceInfo);
HASensorNumber temperatureSensor("temperature", HASensorNumber::PrecisionP1);
HASensorNumber humiditySensor("humidity", HASensorNumber::PrecisionP1);
Adafruit_AHTX0 aht;

static unsigned long lastReadMs = 0;

void setup() {
    Serial.begin(115200);
    Wire.begin();

    if (!aht.begin()) {
        Serial.println("AHT sensor not found.");
    }

    framework.setDebugStream(&Serial);

    temperatureSensor.setName("Temperature");
    temperatureSensor.setDeviceClass("temperature");
    temperatureSensor.setUnitOfMeasurement("°C");
    temperatureSensor.setIcon("mdi:thermometer");

    humiditySensor.setName("Humidity");
    humiditySensor.setDeviceClass("humidity");
    humiditySensor.setUnitOfMeasurement("%");
    humiditySensor.setIcon("mdi:water-percent");

    framework.begin();
}

void loop() {
    framework.loop();

    if (!framework.mqttStarted()) {
        return;
    }

    if (millis() - lastReadMs < kReadIntervalMs) {
        return;
    }
    lastReadMs = millis();

    sensors_event_t humidity, temp;
    aht.getEvent(&humidity, &temp);
    temperatureSensor.setValue(temp.temperature);
    humiditySensor.setValue(humidity.relative_humidity);
}
