// HINWEIS Code-Style: Typen UpperCamelCase, Funktionen/Methoden lowerCamelCase, Variablen lowerCamelCase, Konstanten lowerCamelCase, Makros UPPER_SNAKE_CASE.
/**
 * @file ha_discovery.h
 * @brief Home Assistant MQTT discovery helpers.
 * @author Sascha Markwardt
 */

#pragma once

#include <Arduino.h>
#include <ArduinoJson.h>
#include <PubSubClient.h>

#include <utility>
#include <vector>

// Keep the signature requested by the user while using PubSubClient.
using MQTTClient = PubSubClient;

/// Home Assistant entity category.
enum class HAEntityCategory
{
  None,
  Diagnostic,
  Config,
};

class HADiscoveryEntity;

/// A Home Assistant device with entities and optional sub-devices.
class HADiscoveryDevice
{
public:
  /// Library version string.
  static const char *version();

  static const size_t kMaxIdentifiers = 4;

  /// Create an empty device.
  HADiscoveryDevice();
  /// Create a device with the given name.
  explicit HADiscoveryDevice(const char *name);

  /// Set the device name.
  void setName(const String &name);
  /// Set the device manufacturer.
  void setManufacturer(const String &manufacturer);
  /// Set the device model.
  void setModel(const String &model);
  /// Set the device software version.
  void setSwVersion(const String &sw_version);
  /// Set the device it is connected via.
  void setViaDevice(const String &via_device);

  /// Remove all identifiers.
  void clearIdentifiers();
  /// Add a unique identifier, returns false when full.
  bool addIdentifier(const String &identifier);
  /// Replace identifiers with the provided list.
  void setIdentifiers(const String *identifiers, size_t count);

  /// Primary identifier (first in list) or nullptr.
  const char *primaryIdentifier() const;

  /// Attach an entity to this device.
  bool addEntity(HADiscoveryEntity *entity);
  /// Attach a sub-device and link via_device to this device.
  bool addSubDevice(HADiscoveryDevice *device);

  /// Publish discovery configuration for all entities.
  size_t publishAll(MQTTClient &mqtt) const;

  /// Serialize this device into a JSON object.
  void toJson(JsonObject deviceObj) const;

  /// Number of entities on this device.
  size_t entityCount() const;
  /// Entity at index or nullptr.
  HADiscoveryEntity *entityAt(size_t index) const;
  /// Number of sub-devices.
  size_t subDeviceCount() const;
  /// Sub-device at index or nullptr.
  HADiscoveryDevice *subDeviceAt(size_t index) const;

private:
  String name_;
  String manufacturer_;
  String model_;
  String sw_version_;
  String viaDevice_;

  std::vector<String> identifiers_;

  std::vector<HADiscoveryEntity *> entities_;
  std::vector<HADiscoveryDevice *> subDevices_;
};

/// Base class for Home Assistant discovery entities.
class HADiscoveryEntity
{
public:
  /// Create an empty entity.
  HADiscoveryEntity();
  /// Create an entity with initial identifiers.
  HADiscoveryEntity(const char *name,
                    const char *unique_id,
                    const char *state_topic,
                    const char *node_id,
                    const char *object_id);

  /// Set the display name.
  void setName(const String &name);
  /// Set the unique ID.
  void setUniqueId(const String &unique_id);
  /// Set the state topic.
  void setStateTopic(const String &state_topic);
  /// Set node + object IDs for discovery topic.
  void setDiscoveryIds(const String &node_id, const String &object_id);

  /// Set availability topic.
  void setAvailabilityTopic(const String &availability_topic);
  /// Set icon (mdi string).
  void setIcon(const String &icon);
  /// Set HA entity category.
  void setEntityCategory(HAEntityCategory category);
  /// Bind entity to a device.
  void setDevice(const HADiscoveryDevice *device);

  /// Serialize entity to JSON.
  JsonObject toJson(JsonDocument &doc) const;
  /// Publish discovery config message.
  bool publishDiscovery(MQTTClient &mqtt) const;

protected:
  virtual const char *component() const = 0;
  virtual void addEntityFields(JsonDocument &doc) const = 0;

  String name_;
  String uniqueId_;
  String stateTopic_;
  String availabilityTopic_;
  String icon_;
  HAEntityCategory entityCategory_;
  const HADiscoveryDevice *device_;
  String nodeId_;
  String objectId_;
};

/// Home Assistant sensor device classes.
enum class HASensorDeviceClass
{
  None,
  ApparentPower,
  AQI,
  AtmosphericPressure,
  Battery,
  CarbonDioxide,
  CarbonMonoxide,
  Current,
  DataRate,
  DataSize,
  Date,
  Distance,
  Duration,
  Energy,
  EnergyStorage,
  Enum,
  Frequency,
  Gas,
  Humidity,
  Illuminance,
  Irradiance,
  Moisture,
  Monetary,
  NitrogenDioxide,
  NitrogenMonoxide,
  NitrousOxide,
  Ozone,
  PH,
  PM1,
  PM10,
  PM25,
  Power,
  PowerFactor,
  Precipitation,
  PrecipitationIntensity,
  Pressure,
  ReactivePower,
  SignalStrength,
  SoundPressure,
  Speed,
  SulphurDioxide,
  Temperature,
  Timestamp,
  VolatileOrganicCompounds,
  VolatileOrganicCompoundsParts,
  Voltage,
  Volume,
  VolumeFlowRate,
  VolumeStorage,
  Water,
  Weight,
  WindSpeed,
};

/// Home Assistant sensor state classes.
enum class HASensorStateClass
{
  None,
  Measurement,
  Total,
  TotalIncreasing,
};

/// Discovery helper for HA sensor entities.
class HADiscoverySensor : public HADiscoveryEntity
{
public:
  /// Create an empty sensor.
  HADiscoverySensor();
  /// Create a sensor with initial identifiers.
  HADiscoverySensor(const char *name,
                    const char *unique_id,
                    const char *state_topic,
                    const char *node_id,
                    const char *object_id);

  /// Set unit of measurement.
  void setUnitOfMeasurement(const String &unit);
  /// Set value template.
  void setValueTemplate(const String &value_template);
  /// Set device class.
  void setDeviceClass(HASensorDeviceClass device_class);
  /// Set state class.
  void setStateClass(HASensorStateClass state_class);
  /// Set entity expiration in seconds.
  void setExpireAfter(int expire_after_seconds);

protected:
  const char *component() const override;
  void addEntityFields(JsonDocument &doc) const override;

private:
  String unitOfMeasurement_;
  String valueTemplate_;
  HASensorDeviceClass deviceClass_;
  HASensorStateClass stateClass_;
  int expireAfterSeconds_;
};

/// Home Assistant binary sensor device classes.
enum class HABinarySensorDeviceClass
{
  None,
  Battery,
  BatteryCharging,
  CarbonMonoxide,
  Cold,
  Connectivity,
  Door,
  GarageDoor,
  Gas,
  Heat,
  Light,
  Lock,
  Moisture,
  Motion,
  Moving,
  Occupancy,
  Opening,
  Plug,
  Power,
  Presence,
  Problem,
  Running,
  Safety,
  Smoke,
  Sound,
  Tamper,
  Update,
  Vibration,
  Window,
};

/// Discovery helper for HA binary sensor entities.
class HADiscoveryBinarySensor : public HADiscoveryEntity
{
public:
  /// Create an empty binary sensor.
  HADiscoveryBinarySensor();
  /// Create a binary sensor with initial identifiers.
  HADiscoveryBinarySensor(const char *name,
                          const char *unique_id,
                          const char *state_topic,
                          const char *node_id,
                          const char *object_id);

  /// Set device class.
  void setDeviceClass(HABinarySensorDeviceClass device_class);
  /// Set value template.
  void setValueTemplate(const String &value_template);
  /// Set payload for ON state.
  void setPayloadOn(const String &payload_on);
  /// Set payload for OFF state.
  void setPayloadOff(const String &payload_off);
  /// Set off delay in seconds.
  void setOffDelay(uint32_t off_delay_seconds);

protected:
  const char *component() const override;
  void addEntityFields(JsonDocument &doc) const override;

private:
  HABinarySensorDeviceClass deviceClass_;
  String valueTemplate_;
  String payloadOn_;
  String payloadOff_;
  int32_t offDelaySeconds_;
};

/// Discovery helper for HA select entities.
class HADiscoverySelect : public HADiscoveryEntity
{
public:
  /// Create an empty select.
  HADiscoverySelect();
  /// Create a select with initial identifiers.
  HADiscoverySelect(const char *name,
                    const char *unique_id,
                    const char *state_topic,
                    const char *node_id,
                    const char *object_id);

  /// Set command topic.
  void setCommandTopic(const String &command_topic);
  /// Set selectable options.
  void setOptions(const char *const *options, size_t count);
  /// Set command template.
  void setCommandTemplate(const String &command_template);

protected:
  const char *component() const override;
  void addEntityFields(JsonDocument &doc) const override;

private:
  String commandTopic_;
  const char *const *options_;
  size_t optionsCount_;
  String commandTemplate_;
};

/// Discovery helper for HA switch entities.
class HADiscoverySwitch : public HADiscoveryEntity
{
public:
  /// Create an empty switch.
  HADiscoverySwitch();
  /// Create a switch with initial identifiers.
  HADiscoverySwitch(const char *name,
                    const char *unique_id,
                    const char *state_topic,
                    const char *node_id,
                    const char *object_id);

  /// Set command topic.
  void setCommandTopic(const String &command_topic);
  /// Set payload for ON command.
  void setPayloadOn(const String &payload_on);
  /// Set payload for OFF command.
  void setPayloadOff(const String &payload_off);
  /// Set state for ON.
  void setStateOn(const String &state_on);
  /// Set state for OFF.
  void setStateOff(const String &state_off);
  /// Enable optimistic mode.
  void setOptimistic(bool optimistic);
  /// Retain switch state messages.
  void setRetain(bool retain);

protected:
  const char *component() const override;
  void addEntityFields(JsonDocument &doc) const override;

private:
  String commandTopic_;
  String payloadOn_;
  String payloadOff_;
  String stateOn_;
  String stateOff_;
  bool optimistic_;
  bool retain_;
};

/// Home Assistant number entity modes.
enum class HANumberMode
{
  Auto,
  Box,
  Slider,
};

/// Discovery helper for HA number entities.
class HADiscoveryNumber : public HADiscoveryEntity
{
public:
  /// Create an empty number entity.
  HADiscoveryNumber();
  /// Create a number entity with initial identifiers.
  HADiscoveryNumber(const char *name,
                    const char *unique_id,
                    const char *state_topic,
                    const char *node_id,
                    const char *object_id);

  /// Set command topic.
  void setCommandTopic(const String &command_topic);
  /// Set unit of measurement.
  void setUnitOfMeasurement(const String &unit);
  /// Set minimum value.
  void setMin(float min_value);
  /// Set maximum value.
  void setMax(float max_value);
  /// Set step size.
  void setStep(float step);
  /// Set number input mode.
  void setMode(HANumberMode mode);

protected:
  const char *component() const override;
  void addEntityFields(JsonDocument &doc) const override;

private:
  String commandTopic_;
  String unitOfMeasurement_;
  float min_value_;
  float max_value_;
  float step_;
  HANumberMode mode_;
};

/// Home Assistant text entity modes.
enum class HATextMode
{
  Text,
  Password,
};

/// Discovery helper for HA text entities.
class HADiscoveryText : public HADiscoveryEntity
{
public:
  /// Create an empty text entity.
  HADiscoveryText();
  /// Create a text entity with initial identifiers.
  HADiscoveryText(const char *name,
                  const char *unique_id,
                  const char *state_topic,
                  const char *node_id,
                  const char *object_id);

  /// Set command topic.
  void setCommandTopic(const String &command_topic);
  /// Set minimum length.
  void setMinLength(uint16_t min_length);
  /// Set maximum length.
  void setMaxLength(uint16_t max_length);
  /// Set regex pattern.
  void setPattern(const String &pattern);
  /// Set input mode.
  void setMode(HATextMode mode);

protected:
  const char *component() const override;
  void addEntityFields(JsonDocument &doc) const override;

private:
  String commandTopic_;
  uint16_t minLength_;
  uint16_t maxLength_;
  String pattern_;
  HATextMode mode_;
};

/// Discovery helper for HA button entities.
class HADiscoveryButton : public HADiscoveryEntity
{
public:
  /// Create an empty button entity.
  HADiscoveryButton();
  /// Create a button entity with initial identifiers.
  HADiscoveryButton(const char *name,
                    const char *unique_id,
                    const char *state_topic,
                    const char *node_id,
                    const char *object_id);

  /// Set command topic.
  void setCommandTopic(const String &command_topic);
  /// Set payload for press.
  void setPayloadPress(const String &payload_press);

protected:
  const char *component() const override;
  void addEntityFields(JsonDocument &doc) const override;

private:
  String commandTopic_;
  String payloadPress_;
};

/// Discovery helper for HA event entities.
class HADiscoveryEvent : public HADiscoveryEntity
{
public:
  /// Create an empty event entity.
  HADiscoveryEvent();
  /// Create an event entity with initial identifiers.
  HADiscoveryEvent(const char *name,
                   const char *unique_id,
                   const char *state_topic,
                   const char *node_id,
                   const char *object_id);

  /// Set supported event types.
  void setEventTypes(const char *const *event_types, size_t count);
  /// Set event type template.
  void setEventTypeTemplate(const String &event_type_template);

protected:
  const char *component() const override;
  void addEntityFields(JsonDocument &doc) const override;

private:
  const char *const *eventTypes_;
  size_t eventTypesCount_;
  String eventTypeTemplate_;
};

/// Discovery helper for HA update entities.
class HADiscoveryUpdate : public HADiscoveryEntity
{
public:
  /// Create an empty update entity.
  HADiscoveryUpdate();
  /// Create an update entity with initial identifiers.
  HADiscoveryUpdate(const char *name,
                    const char *unique_id,
                    const char *state_topic,
                    const char *node_id,
                    const char *object_id);

  /// Set command topic.
  void setCommandTopic(const String &command_topic);
  /// Set payload for install command.
  void setPayloadInstall(const String &payload_install);
  /// Set latest version string.
  void setLatestVersion(const String &latest_version);
  /// Set installed version string.
  void setInstalledVersion(const String &installed_version);
  /// Set release URL.
  void setReleaseUrl(const String &release_url);

protected:
  const char *component() const override;
  void addEntityFields(JsonDocument &doc) const override;

private:
  String commandTopic_;
  String payloadInstall_;
  String latestVersion_;
  String installedVersion_;
  String releaseUrl_;
};

/// Discovery helper for HA light entities.
class HADiscoveryLight : public HADiscoveryEntity
{
public:
  /// Create an empty light entity.
  HADiscoveryLight();
  /// Create a light entity with initial identifiers.
  HADiscoveryLight(const char *name,
                   const char *unique_id,
                   const char *state_topic,
                   const char *node_id,
                   const char *object_id);

  /// Set command topic.
  void setCommandTopic(const String &command_topic);
  /// Enable JSON schema.
  void setSchemaJson(bool json_schema);
  /// Enable brightness control.
  void setBrightness(bool supports_brightness);
  /// Enable color temperature control.
  void setColorTemp(bool supports_color_temp);
  /// Enable RGB control.
  void setRgb(bool supports_rgb);

protected:
  const char *component() const override;
  void addEntityFields(JsonDocument &doc) const override;

private:
  String commandTopic_;
  bool schemaJson_;
  bool supportsBrightness_;
  bool supportsColorTemp_;
  bool supportsRgb_;
};

/// Manages discovery entities and publish scheduling.
class HADiscoveryManager
{
public:
  /// Create a manager.
  HADiscoveryManager();

  /// Bind MQTT client.
  void begin(MQTTClient *mqtt);

  /// Create an empty device (owned by caller).
  HADiscoveryDevice *createDevice();
  /// Create a device with a name.
  HADiscoveryDevice *createDevice(const char *name);

  template <typename T, typename... Args>
  /// Create and register a discovery entity.
  T *createEntity(Args &&...args)
  {
    T *entity = new T(std::forward<Args>(args)...);
    entities_.push_back(entity);
    dirty_ = true;
    return entity;
  }

  /// Add a top-level device.
  bool addDevice(HADiscoveryDevice *device);
  /// Add a sub-device to a parent device.
  bool addSubDevice(HADiscoveryDevice *parent, HADiscoveryDevice *child);

  /// Number of top-level devices.
  size_t deviceCount() const;
  /// Device at index or nullptr.
  HADiscoveryDevice *deviceAt(size_t index) const;

  /// Force a full discovery publish cycle.
  void requestPublishAll();
  /// Set discovery publish cycle interval in milliseconds.
  void setCycleIntervalMs(uint32_t intervalMs);
  /// Publish discovery messages over time.
  void loop(uint32_t now_ms = 0);

private:
  void rebuildEntityList();

  MQTTClient *mqtt_;
  std::vector<HADiscoveryDevice *> devices_;
  std::vector<HADiscoveryEntity *> entities_;
  std::vector<HADiscoveryEntity *> publish_entities_;

  bool dirty_;
  uint32_t last_cycle_ms_;
  uint32_t last_send_ms_;
  size_t next_index_;
  uint32_t cycle_interval_ms_;
  bool last_connected_;
};
