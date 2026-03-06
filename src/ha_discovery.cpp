// HINWEIS Code-Style: Typen UpperCamelCase, Funktionen/Methoden lowerCamelCase, Variablen lowerCamelCase, Konstanten lowerCamelCase, Makros UPPER_SNAKE_CASE.

#include "ha_discovery.h"

#include <math.h>

static const char *kSaMaHADiscoveryVersion = "0.1.0";

const char *HADiscoveryDevice::version()
{
  return kSaMaHADiscoveryVersion;
}

static const char *kEntityCategoryNone = nullptr;
static const char *kEntityCategoryDiagnostic = "diagnostic";
static const char *kEntityCategoryConfig = "config";

static const char *entityCategoryToString(HAEntityCategory category)
{
  switch (category)
  {
  case HAEntityCategory::Diagnostic:
    return kEntityCategoryDiagnostic;
  case HAEntityCategory::Config:
    return kEntityCategoryConfig;
  case HAEntityCategory::None:
  default:
    return kEntityCategoryNone;
  }
}

static const char *sensorDeviceClassToString(HASensorDeviceClass device_class)
{
  switch (device_class)
  {
  case HASensorDeviceClass::ApparentPower:
    return "apparent_power";
  case HASensorDeviceClass::AQI:
    return "aqi";
  case HASensorDeviceClass::AtmosphericPressure:
    return "atmospheric_pressure";
  case HASensorDeviceClass::Battery:
    return "battery";
  case HASensorDeviceClass::CarbonDioxide:
    return "carbon_dioxide";
  case HASensorDeviceClass::CarbonMonoxide:
    return "carbon_monoxide";
  case HASensorDeviceClass::Current:
    return "current";
  case HASensorDeviceClass::DataRate:
    return "data_rate";
  case HASensorDeviceClass::DataSize:
    return "data_size";
  case HASensorDeviceClass::Date:
    return "date";
  case HASensorDeviceClass::Distance:
    return "distance";
  case HASensorDeviceClass::Duration:
    return "duration";
  case HASensorDeviceClass::Energy:
    return "energy";
  case HASensorDeviceClass::EnergyStorage:
    return "energy_storage";
  case HASensorDeviceClass::Enum:
    return "enum";
  case HASensorDeviceClass::Frequency:
    return "frequency";
  case HASensorDeviceClass::Gas:
    return "gas";
  case HASensorDeviceClass::Humidity:
    return "humidity";
  case HASensorDeviceClass::Illuminance:
    return "illuminance";
  case HASensorDeviceClass::Irradiance:
    return "irradiance";
  case HASensorDeviceClass::Moisture:
    return "moisture";
  case HASensorDeviceClass::Monetary:
    return "monetary";
  case HASensorDeviceClass::NitrogenDioxide:
    return "nitrogen_dioxide";
  case HASensorDeviceClass::NitrogenMonoxide:
    return "nitrogen_monoxide";
  case HASensorDeviceClass::NitrousOxide:
    return "nitrous_oxide";
  case HASensorDeviceClass::Ozone:
    return "ozone";
  case HASensorDeviceClass::PH:
    return "ph";
  case HASensorDeviceClass::PM1:
    return "pm1";
  case HASensorDeviceClass::PM10:
    return "pm10";
  case HASensorDeviceClass::PM25:
    return "pm25";
  case HASensorDeviceClass::Power:
    return "power";
  case HASensorDeviceClass::PowerFactor:
    return "power_factor";
  case HASensorDeviceClass::Precipitation:
    return "precipitation";
  case HASensorDeviceClass::PrecipitationIntensity:
    return "precipitation_intensity";
  case HASensorDeviceClass::Pressure:
    return "pressure";
  case HASensorDeviceClass::ReactivePower:
    return "reactive_power";
  case HASensorDeviceClass::SignalStrength:
    return "signal_strength";
  case HASensorDeviceClass::SoundPressure:
    return "sound_pressure";
  case HASensorDeviceClass::Speed:
    return "speed";
  case HASensorDeviceClass::SulphurDioxide:
    return "sulphur_dioxide";
  case HASensorDeviceClass::Temperature:
    return "temperature";
  case HASensorDeviceClass::Timestamp:
    return "timestamp";
  case HASensorDeviceClass::VolatileOrganicCompounds:
    return "volatile_organic_compounds";
  case HASensorDeviceClass::VolatileOrganicCompoundsParts:
    return "volatile_organic_compounds_parts";
  case HASensorDeviceClass::Voltage:
    return "voltage";
  case HASensorDeviceClass::Volume:
    return "volume";
  case HASensorDeviceClass::VolumeFlowRate:
    return "volume_flow_rate";
  case HASensorDeviceClass::VolumeStorage:
    return "volume_storage";
  case HASensorDeviceClass::Water:
    return "water";
  case HASensorDeviceClass::Weight:
    return "weight";
  case HASensorDeviceClass::WindSpeed:
    return "wind_speed";
  case HASensorDeviceClass::None:
  default:
    return nullptr;
  }
}

static const char *sensorStateClassToString(HASensorStateClass state_class)
{
  switch (state_class)
  {
  case HASensorStateClass::Measurement:
    return "measurement";
  case HASensorStateClass::Total:
    return "total";
  case HASensorStateClass::TotalIncreasing:
    return "total_increasing";
  case HASensorStateClass::None:
  default:
    return nullptr;
  }
}

static const char *binarySensorDeviceClassToString(HABinarySensorDeviceClass device_class)
{
  switch (device_class)
  {
  case HABinarySensorDeviceClass::Battery:
    return "battery";
  case HABinarySensorDeviceClass::BatteryCharging:
    return "battery_charging";
  case HABinarySensorDeviceClass::CarbonMonoxide:
    return "carbon_monoxide";
  case HABinarySensorDeviceClass::Cold:
    return "cold";
  case HABinarySensorDeviceClass::Connectivity:
    return "connectivity";
  case HABinarySensorDeviceClass::Door:
    return "door";
  case HABinarySensorDeviceClass::GarageDoor:
    return "garage_door";
  case HABinarySensorDeviceClass::Gas:
    return "gas";
  case HABinarySensorDeviceClass::Heat:
    return "heat";
  case HABinarySensorDeviceClass::Light:
    return "light";
  case HABinarySensorDeviceClass::Lock:
    return "lock";
  case HABinarySensorDeviceClass::Moisture:
    return "moisture";
  case HABinarySensorDeviceClass::Motion:
    return "motion";
  case HABinarySensorDeviceClass::Moving:
    return "moving";
  case HABinarySensorDeviceClass::Occupancy:
    return "occupancy";
  case HABinarySensorDeviceClass::Opening:
    return "opening";
  case HABinarySensorDeviceClass::Plug:
    return "plug";
  case HABinarySensorDeviceClass::Power:
    return "power";
  case HABinarySensorDeviceClass::Presence:
    return "presence";
  case HABinarySensorDeviceClass::Problem:
    return "problem";
  case HABinarySensorDeviceClass::Running:
    return "running";
  case HABinarySensorDeviceClass::Safety:
    return "safety";
  case HABinarySensorDeviceClass::Smoke:
    return "smoke";
  case HABinarySensorDeviceClass::Sound:
    return "sound";
  case HABinarySensorDeviceClass::Tamper:
    return "tamper";
  case HABinarySensorDeviceClass::Update:
    return "update";
  case HABinarySensorDeviceClass::Vibration:
    return "vibration";
  case HABinarySensorDeviceClass::Window:
    return "window";
  case HABinarySensorDeviceClass::None:
  default:
    return nullptr;
  }
}

static const char *numberModeToString(HANumberMode mode)
{
  switch (mode)
  {
  case HANumberMode::Box:
    return "box";
  case HANumberMode::Slider:
    return "slider";
  case HANumberMode::Auto:
  default:
    return "auto";
  }
}

static const char *textModeToString(HATextMode mode)
{
  switch (mode)
  {
  case HATextMode::Password:
    return "password";
  case HATextMode::Text:
  default:
    return "text";
  }
}

HADiscoveryDevice::HADiscoveryDevice()
    : name_(),
      manufacturer_(),
      model_(),
      sw_version_(),
      viaDevice_(),
      identifiers_(),
      entities_(),
      subDevices_()
{
}

HADiscoveryDevice::HADiscoveryDevice(const char *name) : HADiscoveryDevice()
{
  name_ = name;
}

void HADiscoveryDevice::setName(const String &name)
{
  name_ = name;
}

void HADiscoveryDevice::setManufacturer(const String &manufacturer)
{
  manufacturer_ = manufacturer;
}

void HADiscoveryDevice::setModel(const String &model)
{
  model_ = model;
}

void HADiscoveryDevice::setSwVersion(const String &sw_version)
{
  sw_version_ = sw_version;
}

void HADiscoveryDevice::setViaDevice(const String &via_device)
{
  viaDevice_ = via_device;
}

void HADiscoveryDevice::clearIdentifiers()
{
  identifiers_.clear();
}

bool HADiscoveryDevice::addIdentifier(const String &identifier)
{
  if (identifier.isEmpty() || identifiers_.size() >= kMaxIdentifiers)
  {
    return false;
  }

  identifiers_.push_back(identifier);
  return true;
}

void HADiscoveryDevice::setIdentifiers(const String *identifiers, size_t count)
{
  identifiers_.clear();
  for (size_t i = 0; i < count && i < kMaxIdentifiers; ++i)
  {
    if (!identifiers[i].isEmpty())
    {
      identifiers_.push_back(identifiers[i]);
    }
  }
}

const char *HADiscoveryDevice::primaryIdentifier() const
{
  if (identifiers_.empty())
  {
    return nullptr;
  }
  return identifiers_[0].c_str();
}

bool HADiscoveryDevice::addEntity(HADiscoveryEntity *entity)
{
  if (!entity)
  {
    return false;
  }

  entities_.push_back(entity);
  entity->setDevice(this);
  return true;
}

bool HADiscoveryDevice::addSubDevice(HADiscoveryDevice *device)
{
  if (!device)
  {
    return false;
  }

  const char *parent_identifier = primaryIdentifier();
  if (parent_identifier)
  {
    device->setViaDevice(parent_identifier);
  }

  subDevices_.push_back(device);
  return true;
}

size_t HADiscoveryDevice::publishAll(MQTTClient &mqtt) const
{
  size_t published = 0;
  for (size_t i = 0; i < entities_.size(); ++i)
  {
    if (entities_[i] && entities_[i]->publishDiscovery(mqtt))
    {
      ++published;
    }
  }

  for (size_t i = 0; i < subDevices_.size(); ++i)
  {
    if (subDevices_[i])
    {
      published += subDevices_[i]->publishAll(mqtt);
    }
  }

  return published;
}

void HADiscoveryDevice::toJson(JsonObject deviceObj) const
{
  if (!identifiers_.empty())
  {
    JsonArray identifiers = deviceObj["identifiers"].to<JsonArray>();
    for (size_t i = 0; i < identifiers_.size(); ++i)
    {
      identifiers.add(identifiers_[i]);
    }
  }

  if (name_.length())
  {
    deviceObj["name"] = name_;
  }
  if (manufacturer_.length())
  {
    deviceObj["manufacturer"] = manufacturer_;
  }
  if (model_.length())
  {
    deviceObj["model"] = model_;
  }
  if (sw_version_.length())
  {
    deviceObj["sw_version"] = sw_version_;
  }
  if (viaDevice_.length())
  {
    deviceObj["via_device"] = viaDevice_;
  }
}

size_t HADiscoveryDevice::entityCount() const
{
  return entities_.size();
}

HADiscoveryEntity *HADiscoveryDevice::entityAt(size_t index) const
{
  if (index >= entities_.size())
  {
    return nullptr;
  }
  return entities_[index];
}

size_t HADiscoveryDevice::subDeviceCount() const
{
  return subDevices_.size();
}

HADiscoveryDevice *HADiscoveryDevice::subDeviceAt(size_t index) const
{
  if (index >= subDevices_.size())
  {
    return nullptr;
  }
  return subDevices_[index];
}

HADiscoveryEntity::HADiscoveryEntity()
    : name_(),
      uniqueId_(),
      stateTopic_(),
      availabilityTopic_(),
      icon_(),
      entityCategory_(HAEntityCategory::None),
      device_(nullptr),
      nodeId_(),
      objectId_()
{
}

HADiscoveryEntity::HADiscoveryEntity(const char *name,
                                     const char *unique_id,
                                     const char *state_topic,
                                     const char *node_id,
                                     const char *object_id)
    : HADiscoveryEntity()
{
  name_ = name;
  uniqueId_ = unique_id;
  stateTopic_ = state_topic;
  nodeId_ = node_id;
  objectId_ = object_id;
}

void HADiscoveryEntity::setName(const String &name)
{
  name_ = name;
}

void HADiscoveryEntity::setUniqueId(const String &unique_id)
{
  uniqueId_ = unique_id;
}

void HADiscoveryEntity::setStateTopic(const String &state_topic)
{
  stateTopic_ = state_topic;
}

void HADiscoveryEntity::setDiscoveryIds(const String &node_id, const String &object_id)
{
  nodeId_ = node_id;
  objectId_ = object_id;
}

void HADiscoveryEntity::setAvailabilityTopic(const String &availability_topic)
{
  availabilityTopic_ = availability_topic;
}

void HADiscoveryEntity::setIcon(const String &icon)
{
  icon_ = icon;
}

void HADiscoveryEntity::setEntityCategory(HAEntityCategory category)
{
  entityCategory_ = category;
}

void HADiscoveryEntity::setDevice(const HADiscoveryDevice *device)
{
  device_ = device;
}

JsonObject HADiscoveryEntity::toJson(JsonDocument &doc) const
{
  JsonObject root = doc.to<JsonObject>();

  if (name_.length())
  {
    root["name"] = name_;
  }

  if (uniqueId_.length())
  {
    root["unique_id"] = uniqueId_;
  }

  if (stateTopic_.length())
  {
    root["state_topic"] = stateTopic_;
  }

  if (availabilityTopic_.length())
  {
    root["availability_topic"] = availabilityTopic_;
  }

  if (icon_.length())
  {
    root["icon"] = icon_;
  }

  const char *category = entityCategoryToString(entityCategory_);
  if (category)
  {
    root["entity_category"] = category;
  }

  if (device_)
  {
    JsonObject deviceObj = root["device"].to<JsonObject>();
    device_->toJson(deviceObj);
  }

  return root;
}

bool HADiscoveryEntity::publishDiscovery(MQTTClient &mqtt) const
{
  if (objectId_.isEmpty())
  {
    return false;
  }

  StaticJsonDocument<1024> doc;
  toJson(doc);
  addEntityFields(doc);

  char payload[1024];
  size_t len = serializeJson(doc, payload, sizeof(payload));
  if (len == 0)
  {
    return false;
  }

  char topic[160];
  if (nodeId_.length())
  {
    snprintf(topic, sizeof(topic), "homeassistant/%s/%s/%s/config", component(), nodeId_.c_str(), objectId_.c_str());
  }
  else
  {
    snprintf(topic, sizeof(topic), "homeassistant/%s/%s/config", component(), objectId_.c_str());
  }
  
  return mqtt.publish(topic, payload, false);
}

HADiscoverySensor::HADiscoverySensor()
    : HADiscoveryEntity(),
      unitOfMeasurement_(),
      valueTemplate_(),
      deviceClass_(HASensorDeviceClass::None),
      stateClass_(HASensorStateClass::None),
      expireAfterSeconds_(-1)
{
}

HADiscoverySensor::HADiscoverySensor(const char *name,
                                     const char *unique_id,
                                     const char *state_topic,
                                     const char *node_id,
                                     const char *object_id)
    : HADiscoveryEntity(name, unique_id, state_topic, node_id, object_id),
      unitOfMeasurement_(""),
      valueTemplate_(""),
      deviceClass_(HASensorDeviceClass::None),
      stateClass_(HASensorStateClass::None),
      expireAfterSeconds_(-1)
{
}

void HADiscoverySensor::setUnitOfMeasurement(const String &unit)
{
  unitOfMeasurement_ = unit;
}

void HADiscoverySensor::setValueTemplate(const String &value_template)
{
  valueTemplate_ = value_template;
}

void HADiscoverySensor::setDeviceClass(HASensorDeviceClass device_class)
{
  deviceClass_ = device_class;
}

void HADiscoverySensor::setStateClass(HASensorStateClass state_class)
{
  stateClass_ = state_class;
}

void HADiscoverySensor::setExpireAfter(int expire_after_seconds)
{
  expireAfterSeconds_ = expire_after_seconds;
}

const char *HADiscoverySensor::component() const
{
  return "sensor";
}

void HADiscoverySensor::addEntityFields(JsonDocument &doc) const
{
  JsonObject root = doc.as<JsonObject>();

  if (unitOfMeasurement_.length())
  {
    root["unit_of_measurement"] = unitOfMeasurement_;
  }

  if (valueTemplate_.length())
  {
    root["value_template"] = valueTemplate_;
  }

  const char *device_class = sensorDeviceClassToString(deviceClass_);
  if (device_class)
  {
    root["device_class"] = device_class;
  }

  const char *state_class = sensorStateClassToString(stateClass_);
  if (state_class)
  {
    root["state_class"] = state_class;
  }

  if (expireAfterSeconds_ > 0)
  {
    root["expire_after"] = expireAfterSeconds_;
  }
}

HADiscoveryBinarySensor::HADiscoveryBinarySensor()
    : HADiscoveryEntity(),
      deviceClass_(HABinarySensorDeviceClass::None),
      valueTemplate_(),
      payloadOn_(),
      payloadOff_(),
      offDelaySeconds_(-1)
{
}

HADiscoveryBinarySensor::HADiscoveryBinarySensor(const char *name,
                                                 const char *unique_id,
                                                 const char *state_topic,
                                                 const char *node_id,
                                                 const char *object_id)
    : HADiscoveryEntity(name, unique_id, state_topic, node_id, object_id),
      deviceClass_(HABinarySensorDeviceClass::None),
      valueTemplate_(""),
      payloadOn_(""),
      payloadOff_(""),
      offDelaySeconds_(-1)
{
}

void HADiscoveryBinarySensor::setDeviceClass(HABinarySensorDeviceClass device_class)
{
  deviceClass_ = device_class;
}

void HADiscoveryBinarySensor::setValueTemplate(const String &value_template)
{
  valueTemplate_ = value_template;
}

void HADiscoveryBinarySensor::setPayloadOn(const String &payload_on)
{
  payloadOn_ = payload_on;
}

void HADiscoveryBinarySensor::setPayloadOff(const String &payload_off)
{
  payloadOff_ = payload_off;
}

void HADiscoveryBinarySensor::setOffDelay(uint32_t off_delay_seconds)
{
  offDelaySeconds_ = static_cast<int32_t>(off_delay_seconds);
}

const char *HADiscoveryBinarySensor::component() const
{
  return "binary_sensor";
}

void HADiscoveryBinarySensor::addEntityFields(JsonDocument &doc) const
{
  JsonObject root = doc.as<JsonObject>();

  const char *device_class = binarySensorDeviceClassToString(deviceClass_);
  if (device_class)
  {
    root["device_class"] = device_class;
  }

  if (valueTemplate_.length())
  {
    root["value_template"] = valueTemplate_;
  }

  if (payloadOn_.length())
  {
    root["payload_on"] = payloadOn_;
  }

  if (payloadOff_.length())
  {
    root["payload_off"] = payloadOff_;
  }

  if (offDelaySeconds_ > 0)
  {
    root["off_delay"] = offDelaySeconds_;
  }
}

HADiscoverySelect::HADiscoverySelect()
    : HADiscoveryEntity(),
      commandTopic_(),
      options_(nullptr),
      optionsCount_(0),
      commandTemplate_()
{
}

HADiscoverySelect::HADiscoverySelect(const char *name,
                                     const char *unique_id,
                                     const char *state_topic,
                                     const char *node_id,
                                     const char *object_id)
    : HADiscoveryEntity(name, unique_id, state_topic, node_id, object_id),
      commandTopic_(""),
      options_(nullptr),
      optionsCount_(0),
      commandTemplate_("")
{
}

void HADiscoverySelect::setCommandTopic(const String &command_topic)
{
  commandTopic_ = command_topic;
}

void HADiscoverySelect::setOptions(const char *const *options, size_t count)
{
  options_ = options;
  optionsCount_ = count;
}

void HADiscoverySelect::setCommandTemplate(const String &command_template)
{
  commandTemplate_ = command_template;
}

const char *HADiscoverySelect::component() const
{
  return "select";
}

void HADiscoverySelect::addEntityFields(JsonDocument &doc) const
{
  JsonObject root = doc.as<JsonObject>();

  if (commandTopic_.length())
  {
    root["command_topic"] = commandTopic_;
  }

  if (options_ && optionsCount_ > 0)
  {
    JsonArray opts = root["options"].to<JsonArray>();
    for (size_t i = 0; i < optionsCount_; ++i)
    {
      opts.add(options_[i]);
    }
  }

  if (commandTemplate_.length())
  {
    root["command_template"] = commandTemplate_;
  }
}

HADiscoverySwitch::HADiscoverySwitch()
    : HADiscoveryEntity(),
      commandTopic_(),
      payloadOn_(),
      payloadOff_(),
      stateOn_(),
      stateOff_(),
      optimistic_(false),
      retain_(false)
{
}

HADiscoverySwitch::HADiscoverySwitch(const char *name,
                                     const char *unique_id,
                                     const char *state_topic,
                                     const char *node_id,
                                     const char *object_id)
    : HADiscoveryEntity(name, unique_id, state_topic, node_id, object_id),
      commandTopic_(""),
      payloadOn_(""),
      payloadOff_(""),
      stateOn_(""),
      stateOff_(""),
      optimistic_(false),
      retain_(false)
{
}

void HADiscoverySwitch::setCommandTopic(const String &command_topic)
{
  commandTopic_ = command_topic;
}

void HADiscoverySwitch::setPayloadOn(const String &payload_on)
{
  payloadOn_ = payload_on;
}

void HADiscoverySwitch::setPayloadOff(const String &payload_off)
{
  payloadOff_ = payload_off;
}

void HADiscoverySwitch::setStateOn(const String &state_on)
{
  stateOn_ = state_on;
}

void HADiscoverySwitch::setStateOff(const String &state_off)
{
  stateOff_ = state_off;
}

void HADiscoverySwitch::setOptimistic(bool optimistic)
{
  optimistic_ = optimistic;
}

void HADiscoverySwitch::setRetain(bool retain)
{
  retain_ = retain;
}

const char *HADiscoverySwitch::component() const
{
  return "switch";
}

void HADiscoverySwitch::addEntityFields(JsonDocument &doc) const
{
  JsonObject root = doc.as<JsonObject>();

  if (commandTopic_.length())
  {
    root["command_topic"] = commandTopic_;
  }

  if (payloadOn_.length())
  {
    root["payload_on"] = payloadOn_;
  }

  if (payloadOff_.length())
  {
    root["payload_off"] = payloadOff_;
  }

  if (stateOn_.length())
  {
    root["state_on"] = stateOn_;
  }

  if (stateOff_.length())
  {
    root["state_off"] = stateOff_;
  }

  if (optimistic_)
  {
    root["optimistic"] = true;
  }

  if (retain_)
  {
    root["retain"] = true;
  }
}

HADiscoveryNumber::HADiscoveryNumber()
    : HADiscoveryEntity(),
      commandTopic_(),
      unitOfMeasurement_(),
      min_value_(NAN),
      max_value_(NAN),
      step_(NAN),
      mode_(HANumberMode::Auto)
{
}

HADiscoveryNumber::HADiscoveryNumber(const char *name,
                                     const char *unique_id,
                                     const char *state_topic,
                                     const char *node_id,
                                     const char *object_id)
    : HADiscoveryEntity(name, unique_id, state_topic, node_id, object_id),
      commandTopic_(""),
      unitOfMeasurement_(""),
      min_value_(NAN),
      max_value_(NAN),
      step_(NAN),
      mode_(HANumberMode::Auto)
{
}

void HADiscoveryNumber::setCommandTopic(const String &command_topic)
{
  commandTopic_ = command_topic;
}

void HADiscoveryNumber::setUnitOfMeasurement(const String &unit)
{
  unitOfMeasurement_ = unit;
}

void HADiscoveryNumber::setMin(float min_value)
{
  min_value_ = min_value;
}

void HADiscoveryNumber::setMax(float max_value)
{
  max_value_ = max_value;
}

void HADiscoveryNumber::setStep(float step)
{
  step_ = step;
}

void HADiscoveryNumber::setMode(HANumberMode mode)
{
  mode_ = mode;
}

const char *HADiscoveryNumber::component() const
{
  return "number";
}

void HADiscoveryNumber::addEntityFields(JsonDocument &doc) const
{
  JsonObject root = doc.as<JsonObject>();

  if (commandTopic_.length())
  {
    root["command_topic"] = commandTopic_;
  }

  if (unitOfMeasurement_.length())
  {
    root["unit_of_measurement"] = unitOfMeasurement_;
  }

  if (!isnan(min_value_))
  {
    root["min"] = min_value_;
  }

  if (!isnan(max_value_))
  {
    root["max"] = max_value_;
  }

  if (!isnan(step_))
  {
    root["step"] = step_;
  }

  root["mode"] = numberModeToString(mode_);
}

HADiscoveryText::HADiscoveryText()
    : HADiscoveryEntity(),
      commandTopic_(),
      minLength_(0),
      maxLength_(0),
      pattern_(),
      mode_(HATextMode::Text)
{
}

HADiscoveryText::HADiscoveryText(const char *name,
                                 const char *unique_id,
                                 const char *state_topic,
                                 const char *node_id,
                                 const char *object_id)
    : HADiscoveryEntity(name, unique_id, state_topic, node_id, object_id),
      commandTopic_(""),
      minLength_(0),
      maxLength_(0),
      pattern_(""),
      mode_(HATextMode::Text)
{
}

void HADiscoveryText::setCommandTopic(const String &command_topic)
{
  commandTopic_ = command_topic;
}

void HADiscoveryText::setMinLength(uint16_t min_length)
{
  minLength_ = min_length;
}

void HADiscoveryText::setMaxLength(uint16_t max_length)
{
  maxLength_ = max_length;
}

void HADiscoveryText::setPattern(const String &pattern)
{
  pattern_ = pattern;
}

void HADiscoveryText::setMode(HATextMode mode)
{
  mode_ = mode;
}

const char *HADiscoveryText::component() const
{
  return "text";
}

void HADiscoveryText::addEntityFields(JsonDocument &doc) const
{
  JsonObject root = doc.as<JsonObject>();

  if (commandTopic_.length())
  {
    root["command_topic"] = commandTopic_;
  }

  if (minLength_ > 0)
  {
    root["min"] = minLength_;
  }

  if (maxLength_ > 0)
  {
    root["max"] = maxLength_;
  }

  if (pattern_.length())
  {
    root["pattern"] = pattern_;
  }

  root["mode"] = textModeToString(mode_);
}

HADiscoveryButton::HADiscoveryButton()
    : HADiscoveryEntity(),
      commandTopic_(),
      payloadPress_()
{
}

HADiscoveryButton::HADiscoveryButton(const char *name,
                                     const char *unique_id,
                                     const char *state_topic,
                                     const char *node_id,
                                     const char *object_id)
    : HADiscoveryEntity(name, unique_id, state_topic, node_id, object_id),
      commandTopic_(""),
      payloadPress_("")
{
}

void HADiscoveryButton::setCommandTopic(const String &command_topic)
{
  commandTopic_ = command_topic;
}

void HADiscoveryButton::setPayloadPress(const String &payload_press)
{
  payloadPress_ = payload_press;
}

const char *HADiscoveryButton::component() const
{
  return "button";
}

void HADiscoveryButton::addEntityFields(JsonDocument &doc) const
{
  JsonObject root = doc.as<JsonObject>();

  if (commandTopic_.length())
  {
    root["command_topic"] = commandTopic_;
  }

  if (payloadPress_.length())
  {
    root["payload_press"] = payloadPress_;
  }
}

HADiscoveryEvent::HADiscoveryEvent()
    : HADiscoveryEntity(),
      eventTypes_(nullptr),
      eventTypesCount_(0),
      eventTypeTemplate_()
{
}

HADiscoveryEvent::HADiscoveryEvent(const char *name,
                                   const char *unique_id,
                                   const char *state_topic,
                                   const char *node_id,
                                   const char *object_id)
    : HADiscoveryEntity(name, unique_id, state_topic, node_id, object_id),
      eventTypes_(nullptr),
      eventTypesCount_(0),
      eventTypeTemplate_("")
{
}

void HADiscoveryEvent::setEventTypes(const char *const *event_types, size_t count)
{
  eventTypes_ = event_types;
  eventTypesCount_ = count;
}

void HADiscoveryEvent::setEventTypeTemplate(const String &event_type_template)
{
  eventTypeTemplate_ = event_type_template;
}

const char *HADiscoveryEvent::component() const
{
  return "event";
}

void HADiscoveryEvent::addEntityFields(JsonDocument &doc) const
{
  JsonObject root = doc.as<JsonObject>();

  if (eventTypes_ && eventTypesCount_ > 0)
  {
    JsonArray types = root["event_types"].to<JsonArray>();
    for (size_t i = 0; i < eventTypesCount_; ++i)
    {
      types.add(eventTypes_[i]);
    }
  }

  if (eventTypeTemplate_.length())
  {
    root["event_type_template"] = eventTypeTemplate_;
  }
}

HADiscoveryUpdate::HADiscoveryUpdate()
    : HADiscoveryEntity(),
      commandTopic_(),
      payloadInstall_(),
      latestVersion_(),
      installedVersion_(),
      releaseUrl_()
{
}

HADiscoveryUpdate::HADiscoveryUpdate(const char *name,
                                     const char *unique_id,
                                     const char *state_topic,
                                     const char *node_id,
                                     const char *object_id)
    : HADiscoveryEntity(name, unique_id, state_topic, node_id, object_id),
      commandTopic_(""),
      payloadInstall_(""),
      latestVersion_(""),
      installedVersion_(""),
      releaseUrl_("")
{
}

void HADiscoveryUpdate::setCommandTopic(const String &command_topic)
{
  commandTopic_ = command_topic;
}

void HADiscoveryUpdate::setPayloadInstall(const String &payload_install)
{
  payloadInstall_ = payload_install;
}

void HADiscoveryUpdate::setLatestVersion(const String &latest_version)
{
  latestVersion_ = latest_version;
}

void HADiscoveryUpdate::setInstalledVersion(const String &installed_version)
{
  installedVersion_ = installed_version;
}

void HADiscoveryUpdate::setReleaseUrl(const String &release_url)
{
  releaseUrl_ = release_url;
}

const char *HADiscoveryUpdate::component() const
{
  return "update";
}

void HADiscoveryUpdate::addEntityFields(JsonDocument &doc) const
{
  JsonObject root = doc.as<JsonObject>();

  if (commandTopic_.length())
  {
    root["command_topic"] = commandTopic_;
  }

  if (payloadInstall_.length())
  {
    root["payload_install"] = payloadInstall_;
  }

  if (latestVersion_.length())
  {
    root["latest_version"] = latestVersion_;
  }

  if (installedVersion_.length())
  {
    root["installed_version"] = installedVersion_;
  }

  if (releaseUrl_.length())
  {
    root["release_url"] = releaseUrl_;
  }
}

HADiscoveryLight::HADiscoveryLight()
    : HADiscoveryEntity(),
      commandTopic_(),
      schemaJson_(false),
      supportsBrightness_(false),
      supportsColorTemp_(false),
      supportsRgb_(false)
{
}

HADiscoveryLight::HADiscoveryLight(const char *name,
                                   const char *unique_id,
                                   const char *state_topic,
                                   const char *node_id,
                                   const char *object_id)
    : HADiscoveryEntity(name, unique_id, state_topic, node_id, object_id),
      commandTopic_(""),
      schemaJson_(false),
      supportsBrightness_(false),
      supportsColorTemp_(false),
      supportsRgb_(false)
{
}

void HADiscoveryLight::setCommandTopic(const String &command_topic)
{
  commandTopic_ = command_topic;
}

void HADiscoveryLight::setSchemaJson(bool json_schema)
{
  schemaJson_ = json_schema;
}

void HADiscoveryLight::setBrightness(bool supports_brightness)
{
  supportsBrightness_ = supports_brightness;
}

void HADiscoveryLight::setColorTemp(bool supports_color_temp)
{
  supportsColorTemp_ = supports_color_temp;
}

void HADiscoveryLight::setRgb(bool supports_rgb)
{
  supportsRgb_ = supports_rgb;
}

const char *HADiscoveryLight::component() const
{
  return "light";
}

void HADiscoveryLight::addEntityFields(JsonDocument &doc) const
{
  JsonObject root = doc.as<JsonObject>();

  if (commandTopic_.length())
  {
    root["command_topic"] = commandTopic_;
  }

  if (schemaJson_)
  {
    root["schema"] = "json";
  }

  if (supportsBrightness_)
  {
    root["brightness"] = true;
  }

  if (supportsColorTemp_)
  {
    root["color_temp"] = true;
  }

  if (supportsRgb_)
  {
    root["rgb"] = true;
  }
}

HADiscoveryManager::HADiscoveryManager()
    : mqtt_(nullptr),
      devices_(),
      entities_(),
      publish_entities_(),
      dirty_(true),
      last_cycle_ms_(0),
      last_send_ms_(0),
      next_index_(0),
      cycle_interval_ms_(60 * 60 * 1000),
      last_connected_(false)
{
}

void HADiscoveryManager::begin(MQTTClient *mqtt)
{
  mqtt_ = mqtt;
}

bool HADiscoveryManager::addDevice(HADiscoveryDevice *device)
{
  if (!device)
  {
    return false;
  }
  devices_.push_back(device);
  dirty_ = true;
  return true;
}

size_t HADiscoveryManager::deviceCount() const
{
  return devices_.size();
}

HADiscoveryDevice *HADiscoveryManager::deviceAt(size_t index) const
{
  if (index >= devices_.size())
  {
    return nullptr;
  }
  return devices_[index];
}

HADiscoveryDevice *HADiscoveryManager::createDevice()
{
  HADiscoveryDevice *device = new HADiscoveryDevice();
  return device;
}

HADiscoveryDevice *HADiscoveryManager::createDevice(const char *name)
{
  HADiscoveryDevice *device = new HADiscoveryDevice(name);
  return device;
}

bool HADiscoveryManager::addSubDevice(HADiscoveryDevice *parent, HADiscoveryDevice *child)
{
  if (!parent || !child)
  {
    return false;
  }
  bool ok = parent->addSubDevice(child);
  if (ok)
  {
    dirty_ = true;
  }
  return ok;
}

void HADiscoveryManager::requestPublishAll()
{
  dirty_ = true;
  last_cycle_ms_ = 0;
  next_index_ = 0;
  last_send_ms_ = 0;
}

void HADiscoveryManager::setCycleIntervalMs(uint32_t intervalMs)
{
  cycle_interval_ms_ = intervalMs;
}

void HADiscoveryManager::loop(uint32_t now_ms)
{
  if (now_ms == 0)
  {
    now_ms = millis();
  }

  if (!mqtt_)
  {
    return;
  }

  const bool connected = mqtt_->connected();
  if (connected && !last_connected_)
  {
    requestPublishAll();
  }
  last_connected_ = connected;

  if (!connected)
  {
    return;
  }

  const uint32_t send_interval_ms = 1000;

  const bool cycle_done = publish_entities_.empty() || next_index_ >= publish_entities_.size();

  if (dirty_ || (cycle_done && (now_ms - last_cycle_ms_) >= cycle_interval_ms_))
  {
    rebuildEntityList();

    last_cycle_ms_ = now_ms;
    next_index_ = 0;
    dirty_ = false;
  }

  if (publish_entities_.empty() || next_index_ >= publish_entities_.size())
  {
    return;
  }

  if (now_ms - last_send_ms_ < send_interval_ms)
  {
    return;
  }

  HADiscoveryEntity *entity = publish_entities_[next_index_];
  if (entity)
  {
    entity->publishDiscovery(*mqtt_);
  }

  last_send_ms_ = now_ms;
  ++next_index_;
}

static void collectDeviceEntities(HADiscoveryDevice *device,
                                  std::vector<HADiscoveryEntity *> &out)
{
  if (!device)
  {
    return;
  }

  const size_t entityCount = device->entityCount();
  for (size_t i = 0; i < entityCount; ++i)
  {
    HADiscoveryEntity *entity = device->entityAt(i);
    if (entity)
    {
      out.push_back(entity);
    }
  }

  const size_t sub_count = device->subDeviceCount();
  for (size_t s = 0; s < sub_count; ++s)
  {
    collectDeviceEntities(device->subDeviceAt(s), out);
  }
}

void HADiscoveryManager::rebuildEntityList()
{
  publish_entities_.clear();
  publish_entities_.reserve(entities_.size());

  for (size_t d = 0; d < devices_.size(); ++d)
  {
    collectDeviceEntities(devices_[d], publish_entities_);
  }
}

