#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <ha_discovery.h>

#define WIFI_SSID "YOUR_SSID"
#define WIFI_PASSWORD "YOUR_PASSWORD"

#define MQTT_HOST "192.168.1.10"
#define MQTT_PORT 1883

WiFiClient wifiClient;
PubSubClient mqttClient(wifiClient);

HADiscoveryManager haDiscovery;
HADiscoveryDevice *mainDevice = nullptr;

static const char *uptimeStateTopic = "demo/device/uptime";
static const char *deviceId = "demo_device";
static const char *deviceName = "Demo Device";

static uint32_t lastPublishMs = 0;

void setupWiFi()
{
  WiFi.mode(WIFI_STA);
  WiFi.setSleep(false);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED)
  {
    delay(200);
  }
}

void setupMQTT()
{
  mqttClient.setServer(MQTT_HOST, MQTT_PORT);
  String clientId = String("hadisco-") + WiFi.macAddress();
  while (!mqttClient.connected())
  {
    mqttClient.connect(clientId.c_str());
    if (!mqttClient.connected())
    {
      delay(200);
    }
  }
}

void setup()
{
  Serial.begin(115200);
  setupWiFi();
  setupMQTT();

  haDiscovery.begin(&mqttClient);

  mainDevice = haDiscovery.createDevice();
  haDiscovery.addDevice(mainDevice);
  mainDevice->setName(deviceName);
  mainDevice->setManufacturer("Sascha Markwardt");
  mainDevice->setModel("Demo");
  mainDevice->addIdentifier(deviceId);

  HADiscoverySensor *uptimeSensor = haDiscovery.createEntity<HADiscoverySensor>();
  uptimeSensor->setName("Uptime");
  uptimeSensor->setUniqueId("demo_device_uptime");
  uptimeSensor->setStateTopic(uptimeStateTopic);
  uptimeSensor->setDiscoveryIds(deviceId, "uptime");
  uptimeSensor->setValueTemplate("{{ value_json.uptime }}");
  uptimeSensor->setUnitOfMeasurement("s");
  uptimeSensor->setEntityCategory(HAEntityCategory::Diagnostic);
  uptimeSensor->setIcon("mdi:timer-outline");
  mainDevice->addEntity(uptimeSensor);

  haDiscovery.requestPublishAll();
}

void loop()
{
  mqttClient.loop();
  haDiscovery.loop();

  const uint32_t nowMs = millis();
  if (nowMs - lastPublishMs >= 5000)
  {
    lastPublishMs = nowMs;
    const uint32_t uptimeSeconds = nowMs / 1000;
    char payload[64];
    snprintf(payload, sizeof(payload), "{\"uptime\":%lu}", static_cast<unsigned long>(uptimeSeconds));
    mqttClient.publish(uptimeStateTopic, payload);
  }
}
