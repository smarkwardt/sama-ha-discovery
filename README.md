# SaMaHADiscovery

Arduino/ESP32 helpers to publish Home Assistant MQTT discovery data.

## Features
- Builds discovery JSON payloads for common HA entities
- Groups entities under devices and sub-devices
- Schedules discovery publishes over MQTT

## Usage
```cpp
#include <PubSubClient.h>
#include <ha_discovery.h>

HADiscoveryManager ha;

void setup() {
  ha.begin(&mqttClient);
  HADiscoveryDevice *device = ha.createDevice();
  ha.addDevice(device);
  device->setName("My Device");
  device->addIdentifier("my_device");

  HADiscoverySensor *sensor = ha.createEntity<HADiscoverySensor>();
  sensor->setName("Uptime");
  sensor->setUniqueId("my_device_uptime");
  sensor->setStateTopic("demo/device/uptime");
  sensor->setDiscoveryIds("my_device", "uptime");
  device->addEntity(sensor);

  ha.requestPublishAll();
}

void loop() {
  ha.loop();
}
```

## License
MIT