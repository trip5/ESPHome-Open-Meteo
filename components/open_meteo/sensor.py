import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import sensor
from esphome.const import CONF_ID, STATE_CLASS_MEASUREMENT

# All constants defined locally for maximum ESPHome version compatibility
CONF_HUMIDITY          = "humidity"
CONF_WIND_DIRECTION    = "wind_direction"
CONF_CLOUD_COVER       = "cloud_cover"
CONF_WEATHER_CODE      = "weather_code"
CONF_IS_DAY            = "is_day"
CONF_UPDATE_TIMESTAMP  = "update_timestamp"

# Unit variant sensor config keys
CONF_TEMPERATURE_C         = "temperature_c"
CONF_TEMPERATURE_F         = "temperature_f"
CONF_APPARENT_TEMPERATURE_C = "apparent_temperature_c"
CONF_APPARENT_TEMPERATURE_F = "apparent_temperature_f"
CONF_PRECIPITATION_MM      = "precipitation_mm"
CONF_PRECIPITATION_IN      = "precipitation_in"
CONF_WIND_SPEED_KMH        = "wind_speed_kmh"
CONF_WIND_SPEED_MS         = "wind_speed_ms"
CONF_WIND_SPEED_MPH        = "wind_speed_mph"
CONF_WIND_SPEED_KN         = "wind_speed_kn"
CONF_WIND_GUSTS_KMH        = "wind_gusts_kmh"
CONF_WIND_GUSTS_MS         = "wind_gusts_ms"
CONF_WIND_GUSTS_MPH        = "wind_gusts_mph"
CONF_WIND_GUSTS_KN         = "wind_gusts_kn"
CONF_PRESSURE_HPA          = "pressure_hpa"
CONF_PRESSURE_MMHG         = "pressure_mmhg"

DEVICE_CLASS_TEMPERATURE = "temperature"
DEVICE_CLASS_HUMIDITY    = "humidity"
DEVICE_CLASS_ATMOSPHERIC_PRESSURE = "atmospheric_pressure"
DEVICE_CLASS_PRECIPITATION = "precipitation"
DEVICE_CLASS_WIND_SPEED  = "wind_speed"

from . import OpenMeteoComponent, open_meteo_ns

DEPENDENCIES = ["open_meteo"]


# ── Schema: each sensor is optional ──────────────────────────────────────────

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(): cv.use_id(OpenMeteoComponent),
        # Temperature
        cv.Optional(CONF_TEMPERATURE_C): sensor.sensor_schema(
            unit_of_measurement="°C",
            accuracy_decimals=1,
            device_class=DEVICE_CLASS_TEMPERATURE,
            state_class=STATE_CLASS_MEASUREMENT,
        ),
        cv.Optional(CONF_TEMPERATURE_F): sensor.sensor_schema(
            unit_of_measurement="°F",
            accuracy_decimals=1,
            device_class=DEVICE_CLASS_TEMPERATURE,
            state_class=STATE_CLASS_MEASUREMENT,
        ),
        # Apparent temperature
        cv.Optional(CONF_APPARENT_TEMPERATURE_C): sensor.sensor_schema(
            unit_of_measurement="°C",
            accuracy_decimals=1,
            device_class=DEVICE_CLASS_TEMPERATURE,
            state_class=STATE_CLASS_MEASUREMENT,
        ),
        cv.Optional(CONF_APPARENT_TEMPERATURE_F): sensor.sensor_schema(
            unit_of_measurement="°F",
            accuracy_decimals=1,
            device_class=DEVICE_CLASS_TEMPERATURE,
            state_class=STATE_CLASS_MEASUREMENT,
        ),
        # Humidity
        cv.Optional(CONF_HUMIDITY): sensor.sensor_schema(
            unit_of_measurement="%",
            accuracy_decimals=0,
            device_class=DEVICE_CLASS_HUMIDITY,
            state_class=STATE_CLASS_MEASUREMENT,
        ),
        # Precipitation
        cv.Optional(CONF_PRECIPITATION_MM): sensor.sensor_schema(
            unit_of_measurement="mm",
            accuracy_decimals=1,
            device_class=DEVICE_CLASS_PRECIPITATION,
            state_class=STATE_CLASS_MEASUREMENT,
        ),
        cv.Optional(CONF_PRECIPITATION_IN): sensor.sensor_schema(
            unit_of_measurement="in",
            accuracy_decimals=2,
            device_class=DEVICE_CLASS_PRECIPITATION,
            state_class=STATE_CLASS_MEASUREMENT,
        ),
        # Wind speed
        cv.Optional(CONF_WIND_SPEED_KMH): sensor.sensor_schema(
            unit_of_measurement="km/h",
            accuracy_decimals=1,
            device_class=DEVICE_CLASS_WIND_SPEED,
            state_class=STATE_CLASS_MEASUREMENT,
        ),
        cv.Optional(CONF_WIND_SPEED_MS): sensor.sensor_schema(
            unit_of_measurement="m/s",
            accuracy_decimals=1,
            device_class=DEVICE_CLASS_WIND_SPEED,
            state_class=STATE_CLASS_MEASUREMENT,
        ),
        cv.Optional(CONF_WIND_SPEED_MPH): sensor.sensor_schema(
            unit_of_measurement="mph",
            accuracy_decimals=1,
            device_class=DEVICE_CLASS_WIND_SPEED,
            state_class=STATE_CLASS_MEASUREMENT,
        ),
        cv.Optional(CONF_WIND_SPEED_KN): sensor.sensor_schema(
            unit_of_measurement="kn",
            accuracy_decimals=1,
            device_class=DEVICE_CLASS_WIND_SPEED,
            state_class=STATE_CLASS_MEASUREMENT,
        ),
        # Wind direction
        cv.Optional(CONF_WIND_DIRECTION): sensor.sensor_schema(
            unit_of_measurement="°",
            accuracy_decimals=0,
            state_class=STATE_CLASS_MEASUREMENT,
        ),
        # Wind gusts
        cv.Optional(CONF_WIND_GUSTS_KMH): sensor.sensor_schema(
            unit_of_measurement="km/h",
            accuracy_decimals=1,
            device_class=DEVICE_CLASS_WIND_SPEED,
            state_class=STATE_CLASS_MEASUREMENT,
        ),
        cv.Optional(CONF_WIND_GUSTS_MS): sensor.sensor_schema(
            unit_of_measurement="m/s",
            accuracy_decimals=1,
            device_class=DEVICE_CLASS_WIND_SPEED,
            state_class=STATE_CLASS_MEASUREMENT,
        ),
        cv.Optional(CONF_WIND_GUSTS_MPH): sensor.sensor_schema(
            unit_of_measurement="mph",
            accuracy_decimals=1,
            device_class=DEVICE_CLASS_WIND_SPEED,
            state_class=STATE_CLASS_MEASUREMENT,
        ),
        cv.Optional(CONF_WIND_GUSTS_KN): sensor.sensor_schema(
            unit_of_measurement="kn",
            accuracy_decimals=1,
            device_class=DEVICE_CLASS_WIND_SPEED,
            state_class=STATE_CLASS_MEASUREMENT,
        ),
        # Cloud cover
        cv.Optional(CONF_CLOUD_COVER): sensor.sensor_schema(
            unit_of_measurement="%",
            accuracy_decimals=0,
            state_class=STATE_CLASS_MEASUREMENT,
        ),
        # Pressure
        cv.Optional(CONF_PRESSURE_HPA): sensor.sensor_schema(
            unit_of_measurement="hPa",
            accuracy_decimals=1,
            device_class=DEVICE_CLASS_ATMOSPHERIC_PRESSURE,
            state_class=STATE_CLASS_MEASUREMENT,
        ),
        cv.Optional(CONF_PRESSURE_MMHG): sensor.sensor_schema(
            unit_of_measurement="mmHg",
            accuracy_decimals=1,
            device_class=DEVICE_CLASS_ATMOSPHERIC_PRESSURE,
            state_class=STATE_CLASS_MEASUREMENT,
        ),
        # Weather code & is_day (unitless)
        cv.Optional(CONF_WEATHER_CODE): sensor.sensor_schema(
            accuracy_decimals=0,
            state_class=STATE_CLASS_MEASUREMENT,
        ),
        cv.Optional(CONF_IS_DAY): sensor.sensor_schema(
            accuracy_decimals=0,
            state_class=STATE_CLASS_MEASUREMENT,
        ),
        # Update timestamp (Unix epoch seconds)
        cv.Optional(CONF_UPDATE_TIMESTAMP): sensor.sensor_schema(
            unit_of_measurement="s",
            accuracy_decimals=0,
            device_class="timestamp",
            state_class=STATE_CLASS_MEASUREMENT,
        ),
    }
)

# ── Code generation ───────────────────────────────────────────────────────────

async def to_code(config):
    var = await cg.get_variable(config[CONF_ID])

    if CONF_TEMPERATURE_C in config:
        s = await sensor.new_sensor(config[CONF_TEMPERATURE_C])
        cg.add(var.set_temperature_c_sensor(s))

    if CONF_TEMPERATURE_F in config:
        s = await sensor.new_sensor(config[CONF_TEMPERATURE_F])
        cg.add(var.set_temperature_f_sensor(s))

    if CONF_APPARENT_TEMPERATURE_C in config:
        s = await sensor.new_sensor(config[CONF_APPARENT_TEMPERATURE_C])
        cg.add(var.set_apparent_temperature_c_sensor(s))

    if CONF_APPARENT_TEMPERATURE_F in config:
        s = await sensor.new_sensor(config[CONF_APPARENT_TEMPERATURE_F])
        cg.add(var.set_apparent_temperature_f_sensor(s))

    if CONF_HUMIDITY in config:
        s = await sensor.new_sensor(config[CONF_HUMIDITY])
        cg.add(var.set_humidity_sensor(s))

    if CONF_PRECIPITATION_MM in config:
        s = await sensor.new_sensor(config[CONF_PRECIPITATION_MM])
        cg.add(var.set_precipitation_mm_sensor(s))

    if CONF_PRECIPITATION_IN in config:
        s = await sensor.new_sensor(config[CONF_PRECIPITATION_IN])
        cg.add(var.set_precipitation_in_sensor(s))

    if CONF_WIND_SPEED_KMH in config:
        s = await sensor.new_sensor(config[CONF_WIND_SPEED_KMH])
        cg.add(var.set_wind_speed_kmh_sensor(s))

    if CONF_WIND_SPEED_MS in config:
        s = await sensor.new_sensor(config[CONF_WIND_SPEED_MS])
        cg.add(var.set_wind_speed_ms_sensor(s))

    if CONF_WIND_SPEED_MPH in config:
        s = await sensor.new_sensor(config[CONF_WIND_SPEED_MPH])
        cg.add(var.set_wind_speed_mph_sensor(s))

    if CONF_WIND_SPEED_KN in config:
        s = await sensor.new_sensor(config[CONF_WIND_SPEED_KN])
        cg.add(var.set_wind_speed_kn_sensor(s))

    if CONF_WIND_DIRECTION in config:
        s = await sensor.new_sensor(config[CONF_WIND_DIRECTION])
        cg.add(var.set_wind_direction_sensor(s))

    if CONF_WIND_GUSTS_KMH in config:
        s = await sensor.new_sensor(config[CONF_WIND_GUSTS_KMH])
        cg.add(var.set_wind_gusts_kmh_sensor(s))

    if CONF_WIND_GUSTS_MS in config:
        s = await sensor.new_sensor(config[CONF_WIND_GUSTS_MS])
        cg.add(var.set_wind_gusts_ms_sensor(s))

    if CONF_WIND_GUSTS_MPH in config:
        s = await sensor.new_sensor(config[CONF_WIND_GUSTS_MPH])
        cg.add(var.set_wind_gusts_mph_sensor(s))

    if CONF_WIND_GUSTS_KN in config:
        s = await sensor.new_sensor(config[CONF_WIND_GUSTS_KN])
        cg.add(var.set_wind_gusts_kn_sensor(s))

    if CONF_CLOUD_COVER in config:
        s = await sensor.new_sensor(config[CONF_CLOUD_COVER])
        cg.add(var.set_cloud_cover_sensor(s))

    if CONF_PRESSURE_HPA in config:
        s = await sensor.new_sensor(config[CONF_PRESSURE_HPA])
        cg.add(var.set_pressure_hpa_sensor(s))

    if CONF_PRESSURE_MMHG in config:
        s = await sensor.new_sensor(config[CONF_PRESSURE_MMHG])
        cg.add(var.set_pressure_mmhg_sensor(s))

    if CONF_WEATHER_CODE in config:
        s = await sensor.new_sensor(config[CONF_WEATHER_CODE])
        cg.add(var.set_weather_code_sensor(s))

    if CONF_IS_DAY in config:
        s = await sensor.new_sensor(config[CONF_IS_DAY])
        cg.add(var.set_is_day_sensor(s))

    if CONF_UPDATE_TIMESTAMP in config:
        s = await sensor.new_sensor(config[CONF_UPDATE_TIMESTAMP])
        cg.add(var.set_update_timestamp_sensor(s))
