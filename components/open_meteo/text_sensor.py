import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import text_sensor
from esphome.const import CONF_ID

from . import OpenMeteoComponent, open_meteo_ns

DEPENDENCIES = ["open_meteo"]

CONF_WEATHER_DESCRIPTION = "weather_description"
CONF_UPDATE_TIME         = "update_time"
CONF_WIND_DIRECTION_SHORT = "wind_direction_short"
CONF_WIND_DIRECTION_LONG = "wind_direction_long"

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(): cv.use_id(OpenMeteoComponent),
        cv.Optional(CONF_WEATHER_DESCRIPTION): text_sensor.text_sensor_schema(),
        cv.Optional(CONF_UPDATE_TIME): text_sensor.text_sensor_schema(),
        cv.Optional(CONF_WIND_DIRECTION_SHORT): text_sensor.text_sensor_schema(),
        cv.Optional(CONF_WIND_DIRECTION_LONG): text_sensor.text_sensor_schema(),
    }
)

async def to_code(config):
    var = await cg.get_variable(config[CONF_ID])

    if CONF_WEATHER_DESCRIPTION in config:
        s = await text_sensor.new_text_sensor(config[CONF_WEATHER_DESCRIPTION])
        cg.add(var.set_weather_description_sensor(s))

    if CONF_UPDATE_TIME in config:
        s = await text_sensor.new_text_sensor(config[CONF_UPDATE_TIME])
        cg.add(var.set_update_time_sensor(s))

    if CONF_WIND_DIRECTION_SHORT in config:
        s = await text_sensor.new_text_sensor(config[CONF_WIND_DIRECTION_SHORT])
        cg.add(var.set_wind_direction_short_sensor(s))

    if CONF_WIND_DIRECTION_LONG in config:
        s = await text_sensor.new_text_sensor(config[CONF_WIND_DIRECTION_LONG])
        cg.add(var.set_wind_direction_long_sensor(s))
