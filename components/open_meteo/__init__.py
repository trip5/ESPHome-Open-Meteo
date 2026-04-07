import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import http_request
from esphome.const import CONF_ID, CONF_LATITUDE, CONF_LONGITUDE

DEPENDENCIES = ["http_request"]
AUTO_LOAD = ["json", "sensor", "text_sensor"]
CODEOWNERS = ["@trip5"]

# ── Namespace / class ─────────────────────────────────────────────────────────

open_meteo_ns = cg.esphome_ns.namespace("open_meteo")
OpenMeteoComponent = open_meteo_ns.class_(
    "OpenMeteoComponent", cg.PollingComponent
)

# ── Config key constants ──────────────────────────────────────────────────────

CONF_HTTP_REQUEST_ID = "http_request_id"
CONF_USE_HTTPS       = "use_https"

# ── Config schema ─────────────────────────────────────────────────────────────

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(): cv.declare_id(OpenMeteoComponent),
        cv.GenerateID(CONF_HTTP_REQUEST_ID): cv.use_id(
            http_request.HttpRequestComponent
        ),
        cv.Required(CONF_LATITUDE): cv.templatable(cv.float_range(-90, 90)),
        cv.Required(CONF_LONGITUDE): cv.templatable(cv.float_range(-180, 180)),
        cv.Optional(CONF_USE_HTTPS, default=True): cv.boolean,
    }
).extend(cv.polling_component_schema("15min"))

# ── Code generation ───────────────────────────────────────────────────────────

async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)

    # Wire the http_request dependency
    req = await cg.get_variable(config[CONF_HTTP_REQUEST_ID])
    cg.add(var.set_http_request(req))

    # Latitude / longitude (may be lambda or plain float)
    lat = await cg.templatable(config[CONF_LATITUDE], args=[], output_type=cg.float_)
    cg.add(var.set_latitude(lat))

    lon = await cg.templatable(config[CONF_LONGITUDE], args=[], output_type=cg.float_)
    cg.add(var.set_longitude(lon))

    # Protocol
    cg.add(var.set_use_https(config[CONF_USE_HTTPS]))
