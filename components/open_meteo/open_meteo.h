#pragma once

#include "esphome/core/component.h"
#include "esphome/components/sensor/sensor.h"
#include "esphome/components/text_sensor/text_sensor.h"
#include "esphome/components/http_request/http_request.h"

#include <functional>
#include <string>

namespace esphome {
namespace open_meteo {

class OpenMeteoComponent : public PollingComponent {
 public:
  // ── Setup / lifecycle ────────────────────────────────────────────────────
  void setup() override;
  void update() override;
  void dump_config() override;
  float get_setup_priority() const override;

  // ── Config setters (called from generated main.cpp before setup) ─────────
  void set_http_request(http_request::HttpRequestComponent *req) { this->http_request_ = req; }
  void set_latitude(std::function<float()> lat)  { this->latitude_  = std::move(lat); }
  void set_longitude(std::function<float()> lon) { this->longitude_ = std::move(lon); }
  void set_use_https(bool v)                     { this->use_https_ = v; }
  
  // ── Retry config setters ──────────────────────────────────────────────────
  void set_retry_count(std::function<uint8_t()> fn)         { this->retry_count_ = std::move(fn); }
  void set_retry_initial_delay_ms(std::function<uint32_t()> fn) { this->retry_initial_delay_ms_ = std::move(fn); }
  void set_retry_multiplier(std::function<float()> fn)      { this->retry_multiplier_ = std::move(fn); }

  // ── Numeric sensor setters (all unit variants) ────────────────────────────
  void set_temperature_c_sensor(sensor::Sensor *s)          { this->temperature_c_sensor_          = s; }
  void set_temperature_f_sensor(sensor::Sensor *s)          { this->temperature_f_sensor_          = s; }
  void set_apparent_temperature_c_sensor(sensor::Sensor *s) { this->apparent_temperature_c_sensor_ = s; }
  void set_apparent_temperature_f_sensor(sensor::Sensor *s) { this->apparent_temperature_f_sensor_ = s; }
  void set_humidity_sensor(sensor::Sensor *s)               { this->humidity_sensor_               = s; }
  void set_precipitation_mm_sensor(sensor::Sensor *s)       { this->precipitation_mm_sensor_       = s; }
  void set_precipitation_in_sensor(sensor::Sensor *s)       { this->precipitation_in_sensor_       = s; }
  void set_wind_speed_kmh_sensor(sensor::Sensor *s)         { this->wind_speed_kmh_sensor_         = s; }
  void set_wind_speed_ms_sensor(sensor::Sensor *s)          { this->wind_speed_ms_sensor_          = s; }
  void set_wind_speed_mph_sensor(sensor::Sensor *s)         { this->wind_speed_mph_sensor_         = s; }
  void set_wind_speed_kn_sensor(sensor::Sensor *s)          { this->wind_speed_kn_sensor_          = s; }
  void set_wind_direction_sensor(sensor::Sensor *s)         { this->wind_direction_sensor_         = s; }
  void set_wind_gusts_kmh_sensor(sensor::Sensor *s)         { this->wind_gusts_kmh_sensor_         = s; }
  void set_wind_gusts_ms_sensor(sensor::Sensor *s)          { this->wind_gusts_ms_sensor_          = s; }
  void set_wind_gusts_mph_sensor(sensor::Sensor *s)         { this->wind_gusts_mph_sensor_         = s; }
  void set_wind_gusts_kn_sensor(sensor::Sensor *s)          { this->wind_gusts_kn_sensor_          = s; }
  void set_cloud_cover_sensor(sensor::Sensor *s)            { this->cloud_cover_sensor_            = s; }
  void set_pressure_hpa_sensor(sensor::Sensor *s)           { this->pressure_hpa_sensor_           = s; }
  void set_pressure_mmhg_sensor(sensor::Sensor *s)          { this->pressure_mmhg_sensor_          = s; }
  void set_weather_code_sensor(sensor::Sensor *s)           { this->weather_code_sensor_           = s; }
  void set_is_day_sensor(sensor::Sensor *s)                 { this->is_day_sensor_                 = s; }
  void set_update_timestamp_sensor(sensor::Sensor *s)       { this->update_timestamp_sensor_       = s; }

  // ── Text sensor setters ───────────────────────────────────────────────────
  void set_weather_description_sensor(text_sensor::TextSensor *s)  { this->weather_description_sensor_  = s; }
  void set_update_time_sensor(text_sensor::TextSensor *s)          { this->update_time_sensor_          = s; }
  void set_wind_direction_short_sensor(text_sensor::TextSensor *s) { this->wind_direction_short_sensor_ = s; }
  void set_wind_direction_long_sensor(text_sensor::TextSensor *s)  { this->wind_direction_long_sensor_  = s; }

 protected:
  std::string build_url_();
  void attempt_request_(uint8_t attempt, uint8_t max_attempts, uint32_t initial_delay_ms, float multiplier);
  void process_response_(std::string body);
  static const char *wmo_description(int code);
  static void compass_direction(float degrees, const char **short_form, const char **long_form);
  static bool should_retry_http_error(int status_code);

  http_request::HttpRequestComponent *http_request_{nullptr};
  std::function<float()> latitude_{};
  std::function<float()> longitude_{};
  bool use_https_{true};
  
  std::function<uint8_t()> retry_count_{};
  std::function<uint32_t()> retry_initial_delay_ms_{};
  std::function<float()> retry_multiplier_{};
  
  std::string current_url_{};  // Store URL for retries

  sensor::Sensor *temperature_c_sensor_{nullptr};
  sensor::Sensor *temperature_f_sensor_{nullptr};
  sensor::Sensor *apparent_temperature_c_sensor_{nullptr};
  sensor::Sensor *apparent_temperature_f_sensor_{nullptr};
  sensor::Sensor *humidity_sensor_{nullptr};
  sensor::Sensor *precipitation_mm_sensor_{nullptr};
  sensor::Sensor *precipitation_in_sensor_{nullptr};
  sensor::Sensor *wind_speed_kmh_sensor_{nullptr};
  sensor::Sensor *wind_speed_ms_sensor_{nullptr};
  sensor::Sensor *wind_speed_mph_sensor_{nullptr};
  sensor::Sensor *wind_speed_kn_sensor_{nullptr};
  sensor::Sensor *wind_direction_sensor_{nullptr};
  sensor::Sensor *wind_gusts_kmh_sensor_{nullptr};
  sensor::Sensor *wind_gusts_ms_sensor_{nullptr};
  sensor::Sensor *wind_gusts_mph_sensor_{nullptr};
  sensor::Sensor *wind_gusts_kn_sensor_{nullptr};
  sensor::Sensor *cloud_cover_sensor_{nullptr};
  sensor::Sensor *pressure_hpa_sensor_{nullptr};
  sensor::Sensor *pressure_mmhg_sensor_{nullptr};
  sensor::Sensor *weather_code_sensor_{nullptr};
  sensor::Sensor *is_day_sensor_{nullptr};
  sensor::Sensor *update_timestamp_sensor_{nullptr};

  text_sensor::TextSensor *weather_description_sensor_{nullptr};
  text_sensor::TextSensor *update_time_sensor_{nullptr};
  text_sensor::TextSensor *wind_direction_short_sensor_{nullptr};
  text_sensor::TextSensor *wind_direction_long_sensor_{nullptr};
};

}  // namespace open_meteo
}  // namespace esphome
