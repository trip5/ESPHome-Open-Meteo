#include "open_meteo.h"
#include "esphome/core/log.h"
#include "esphome/core/application.h"
#include "esphome/components/json/json_util.h"

#include <cstdio>
#include <cstring>

namespace esphome {
namespace open_meteo {

static const char *const TAG = "open_meteo";

// Maximum response body size we will accept (bytes)
static const size_t MAX_BODY_SIZE = 4096;
// Read chunk size
static const size_t READ_CHUNK = 512;

// ── Lifecycle ────────────────────────────────────────────────────────────────

float OpenMeteoComponent::get_setup_priority() const {
  return setup_priority::AFTER_WIFI;
}

void OpenMeteoComponent::setup() {
  // Nothing to initialise – HTTP is fired on the first update() call.
}

void OpenMeteoComponent::dump_config() {
  ESP_LOGCONFIG(TAG, "Open-Meteo:");
  ESP_LOGCONFIG(TAG, "  Protocol: %s", this->use_https_ ? "HTTPS" : "HTTP");
  LOG_SENSOR("  ", "Temperature (°C)",          this->temperature_c_sensor_);
  LOG_SENSOR("  ", "Temperature (°F)",          this->temperature_f_sensor_);
  LOG_SENSOR("  ", "Apparent temp (°C)",        this->apparent_temperature_c_sensor_);
  LOG_SENSOR("  ", "Apparent temp (°F)",        this->apparent_temperature_f_sensor_);
  LOG_SENSOR("  ", "Humidity",                  this->humidity_sensor_);
  LOG_SENSOR("  ", "Precipitation (mm)",        this->precipitation_mm_sensor_);
  LOG_SENSOR("  ", "Precipitation (in)",        this->precipitation_in_sensor_);
  LOG_SENSOR("  ", "Wind speed (km/h)",         this->wind_speed_kmh_sensor_);
  LOG_SENSOR("  ", "Wind speed (m/s)",          this->wind_speed_ms_sensor_);
  LOG_SENSOR("  ", "Wind speed (mph)",          this->wind_speed_mph_sensor_);
  LOG_SENSOR("  ", "Wind speed (kn)",           this->wind_speed_kn_sensor_);
  LOG_SENSOR("  ", "Wind direction",            this->wind_direction_sensor_);
  LOG_SENSOR("  ", "Wind gusts (km/h)",         this->wind_gusts_kmh_sensor_);
  LOG_SENSOR("  ", "Wind gusts (m/s)",          this->wind_gusts_ms_sensor_);
  LOG_SENSOR("  ", "Wind gusts (mph)",          this->wind_gusts_mph_sensor_);
  LOG_SENSOR("  ", "Wind gusts (kn)",           this->wind_gusts_kn_sensor_);
  LOG_SENSOR("  ", "Cloud cover",               this->cloud_cover_sensor_);
  LOG_SENSOR("  ", "Pressure (hPa)",            this->pressure_hpa_sensor_);
  LOG_SENSOR("  ", "Pressure (mmHg)",           this->pressure_mmhg_sensor_);
  LOG_SENSOR("  ", "Weather code",              this->weather_code_sensor_);
  LOG_SENSOR("  ", "Is day",                    this->is_day_sensor_);
  LOG_SENSOR("  ", "Update timestamp",          this->update_timestamp_sensor_);
  LOG_TEXT_SENSOR("  ", "Weather description",  this->weather_description_sensor_);
  LOG_TEXT_SENSOR("  ", "Update time",          this->update_time_sensor_);
  LOG_TEXT_SENSOR("  ", "Wind direction (short)", this->wind_direction_short_sensor_);
  LOG_TEXT_SENSOR("  ", "Wind direction (long)", this->wind_direction_long_sensor_);
}

// ── URL builder ──────────────────────────────────────────────────────────────

std::string OpenMeteoComponent::build_url_() {
  float lat = this->latitude_();
  float lon = this->longitude_();

  // Build the comma-separated list of fields we actually need
  std::string fields;
  auto add_field = [&fields](const char *f) {
    if (!fields.empty()) fields += ',';
    fields += f;
  };

  if (this->temperature_c_sensor_ || this->temperature_f_sensor_)
    add_field("temperature_2m");
  if (this->apparent_temperature_c_sensor_ || this->apparent_temperature_f_sensor_)
    add_field("apparent_temperature");
  if (this->humidity_sensor_)
    add_field("relative_humidity_2m");
  if (this->precipitation_mm_sensor_ || this->precipitation_in_sensor_)
    add_field("precipitation");
  if (this->wind_speed_kmh_sensor_ || this->wind_speed_ms_sensor_ ||
      this->wind_speed_mph_sensor_ || this->wind_speed_kn_sensor_)
    add_field("wind_speed_10m");
  if (this->wind_direction_sensor_ || this->wind_direction_short_sensor_ || 
      this->wind_direction_long_sensor_)
    add_field("wind_direction_10m");
  if (this->wind_gusts_kmh_sensor_ || this->wind_gusts_ms_sensor_ ||
      this->wind_gusts_mph_sensor_ || this->wind_gusts_kn_sensor_)
    add_field("wind_gusts_10m");
  if (this->cloud_cover_sensor_)
    add_field("cloud_cover");
  if (this->pressure_hpa_sensor_ || this->pressure_mmhg_sensor_)
    add_field("surface_pressure");
  if (this->weather_code_sensor_ || this->weather_description_sensor_)
    add_field("weather_code");
  if (this->is_day_sensor_)
    add_field("is_day");
  // update_time_sensor_ comes for free (always in the response)

  if (fields.empty()) {
    // Nothing configured – nothing to request
    return "";
  }

  char url[768];
  snprintf(url, sizeof(url),
           "%s://api.open-meteo.com/v1/forecast"
           "?latitude=%.6f&longitude=%.6f"
           "&current=%s"
           "&temperature_unit=celsius"
           "&wind_speed_unit=kmh"
           "&precipitation_unit=mm",
           this->use_https_ ? "https" : "http",
           lat, lon,
           fields.c_str());

  return std::string(url);
}

// ── Poll ─────────────────────────────────────────────────────────────────────

void OpenMeteoComponent::update() {
  std::string url = this->build_url_();
  if (url.empty()) {
    ESP_LOGW(TAG, "No sensors configured – skipping update");
    return;
  }

  // ── Get and validate retry parameters ──────────────────────────────────────
  
  // Get values from lambdas or use defaults (5 retries with exponential backoff)
  uint8_t retry_count = this->retry_count_ ? this->retry_count_() : 5;
  uint32_t initial_delay_ms = this->retry_initial_delay_ms_ ? this->retry_initial_delay_ms_() : 2000;
  float multiplier = this->retry_multiplier_ ? this->retry_multiplier_() : 2.0f;
  
  // Clamp to valid ranges
  if (retry_count > 20) {
    ESP_LOGW(TAG, "retry_count clamped from %u to 20", retry_count);
    retry_count = 20;
  }
  
  if (initial_delay_ms > 300000) {
    ESP_LOGW(TAG, "retry_initial_delay_ms clamped from %u to 300000", initial_delay_ms);
    initial_delay_ms = 300000;
  }
  
  if (multiplier < 1.0f) {
    ESP_LOGW(TAG, "retry_multiplier clamped from %.3f to 1.0", multiplier);
    multiplier = 1.0f;
  } else if (multiplier > 10.0f) {
    ESP_LOGW(TAG, "retry_multiplier clamped from %.3f to 10.0", multiplier);
    multiplier = 10.0f;
  }
  
  // Calculate total retry time and apply 6-minute safety override if needed
  if (retry_count > 0 && initial_delay_ms > 0) {
    float total_delay_ms;
    if (std::abs(multiplier - 1.0f) < 0.001f) {
      // Linear case: multiplier ≈ 1.0, avoid division by zero
      total_delay_ms = initial_delay_ms * retry_count;
    } else {
      // Geometric series: sum = a * (r^n - 1) / (r - 1)
      total_delay_ms = initial_delay_ms * (std::pow(multiplier, retry_count) - 1.0f) / (multiplier - 1.0f);
    }
    
    if (total_delay_ms > 360000.0f) {  // 6 minutes
      ESP_LOGW(TAG, "Total retry time would be %.0fs (>6min), using safe defaults (5 retries, 3x multiplier)", 
               total_delay_ms / 1000.0f);
      retry_count = 5;
      multiplier = 3.0f;
    }
  }

  // Store URL for retries and start first attempt
  this->current_url_ = url;
  uint8_t max_attempts = retry_count + 1;  // +1 for initial attempt
  this->attempt_request_(1, max_attempts, initial_delay_ms, multiplier);
}

// ── Attempt HTTP request (non-blocking with retries) ─────────────────────────

void OpenMeteoComponent::attempt_request_(uint8_t attempt, uint8_t max_attempts, 
                                          uint32_t initial_delay_ms, float multiplier) {
  if (attempt > 1) {
    ESP_LOGI(TAG, "Retry attempt %u/%u", attempt, max_attempts);
  }
  
  ESP_LOGD(TAG, "GET %s", this->current_url_.c_str());

  auto container = this->http_request_->get(this->current_url_);
  if (!container) {
    ESP_LOGW(TAG, "HTTP request failed (null container)");
    
    // Retry on connection failure
    if (attempt < max_attempts) {
      uint32_t delay_ms = initial_delay_ms * std::pow(multiplier, attempt - 1);
      ESP_LOGI(TAG, "Retrying in %ums (non-blocking)...", delay_ms);
      this->set_timeout(delay_ms, [this, attempt, max_attempts, initial_delay_ms, multiplier]() {
        this->attempt_request_(attempt + 1, max_attempts, initial_delay_ms, multiplier);
      });
      return;
    }
    
    ESP_LOGW(TAG, "Max retries (%u) exhausted, giving up", max_attempts - 1);
    return;
  }
  
  int status = container->status_code;
  
  if (status != 200) {
    bool should_retry = should_retry_http_error(status);
    ESP_LOGW(TAG, "HTTP status %d%s", status, should_retry ? " (retriable)" : " (non-retriable)");
    container->end();
    
    if (!should_retry) {
      ESP_LOGW(TAG, "Non-retriable error, giving up");
      return;
    }
    
    if (attempt < max_attempts) {
      uint32_t delay_ms = initial_delay_ms * std::pow(multiplier, attempt - 1);
      ESP_LOGI(TAG, "Retrying in %ums (non-blocking)...", delay_ms);
      this->set_timeout(delay_ms, [this, attempt, max_attempts, initial_delay_ms, multiplier]() {
        this->attempt_request_(attempt + 1, max_attempts, initial_delay_ms, multiplier);
      });
      return;
    }
    
    ESP_LOGW(TAG, "Max retries (%u) exhausted, giving up", max_attempts - 1);
    return;
  }
  
  // Success - read body
  if (attempt > 1) {
    ESP_LOGI(TAG, "HTTP request succeeded on attempt %u", attempt);
  }

  // Read body in chunks
  std::string body;
  body.reserve(512);
  uint8_t buf[READ_CHUNK];
  size_t n;
  while ((n = container->read(buf, READ_CHUNK)) > 0) {
    body.append(reinterpret_cast<char *>(buf), n);
    if (body.size() > MAX_BODY_SIZE) {
      ESP_LOGW(TAG, "Response exceeds %u bytes – aborting", (unsigned) MAX_BODY_SIZE);
      container->end();
      return;
    }
  }
  container->end();

  ESP_LOGD(TAG, "Response body (%u bytes): %s", (unsigned) body.size(), body.c_str());
  
  // Process the response
  this->process_response_(body);
}

// ── Process JSON response and update sensors ─────────────────────────────────

void OpenMeteoComponent::process_response_(std::string body) {
  // Parse JSON
  bool ok = json::parse_json(body, [this](JsonObject root) -> bool {
    if (root["current"].isNull()) {
      ESP_LOGW(TAG, "JSON has no 'current' key");
      return false;
    }
    JsonObject c = root["current"];

    // Temperature (Celsius from API)
    if (!c["temperature_2m"].isNull()) {
      float temp_c = c["temperature_2m"].as<float>();
      if (this->temperature_c_sensor_)
        this->temperature_c_sensor_->publish_state(temp_c);
      if (this->temperature_f_sensor_)
        this->temperature_f_sensor_->publish_state(temp_c * 9.0f / 5.0f + 32.0f);
    }

    // Apparent temperature (Celsius from API)
    if (!c["apparent_temperature"].isNull()) {
      float app_c = c["apparent_temperature"].as<float>();
      if (this->apparent_temperature_c_sensor_)
        this->apparent_temperature_c_sensor_->publish_state(app_c);
      if (this->apparent_temperature_f_sensor_)
        this->apparent_temperature_f_sensor_->publish_state(app_c * 9.0f / 5.0f + 32.0f);
    }

    // Humidity (no conversion)
    if (this->humidity_sensor_ && !c["relative_humidity_2m"].isNull())
      this->humidity_sensor_->publish_state(c["relative_humidity_2m"].as<float>());

    // Precipitation (mm from API)
    if (!c["precipitation"].isNull()) {
      float precip_mm = c["precipitation"].as<float>();
      if (this->precipitation_mm_sensor_)
        this->precipitation_mm_sensor_->publish_state(precip_mm);
      if (this->precipitation_in_sensor_)
        this->precipitation_in_sensor_->publish_state(precip_mm / 25.4f);
    }

    // Wind speed (km/h from API)
    if (!c["wind_speed_10m"].isNull()) {
      float wind_kmh = c["wind_speed_10m"].as<float>();
      if (this->wind_speed_kmh_sensor_)
        this->wind_speed_kmh_sensor_->publish_state(wind_kmh);
      if (this->wind_speed_ms_sensor_)
        this->wind_speed_ms_sensor_->publish_state(wind_kmh / 3.6f);
      if (this->wind_speed_mph_sensor_)
        this->wind_speed_mph_sensor_->publish_state(wind_kmh * 0.621371f);
      if (this->wind_speed_kn_sensor_)
        this->wind_speed_kn_sensor_->publish_state(wind_kmh * 0.539957f);
    }

    // Wind direction (no conversion)
    if (!c["wind_direction_10m"].isNull()) {
      float wind_deg = c["wind_direction_10m"].as<float>();
      if (this->wind_direction_sensor_)
        this->wind_direction_sensor_->publish_state(wind_deg);
      
      // Compass direction text
      if (this->wind_direction_short_sensor_ || this->wind_direction_long_sensor_) {
        const char *short_form = nullptr;
        const char *long_form = nullptr;
        compass_direction(wind_deg, &short_form, &long_form);
        if (this->wind_direction_short_sensor_ && short_form)
          this->wind_direction_short_sensor_->publish_state(short_form);
        if (this->wind_direction_long_sensor_ && long_form)
          this->wind_direction_long_sensor_->publish_state(long_form);
      }
    }

    // Wind gusts (km/h from API)
    if (!c["wind_gusts_10m"].isNull()) {
      float gusts_kmh = c["wind_gusts_10m"].as<float>();
      if (this->wind_gusts_kmh_sensor_)
        this->wind_gusts_kmh_sensor_->publish_state(gusts_kmh);
      if (this->wind_gusts_ms_sensor_)
        this->wind_gusts_ms_sensor_->publish_state(gusts_kmh / 3.6f);
      if (this->wind_gusts_mph_sensor_)
        this->wind_gusts_mph_sensor_->publish_state(gusts_kmh * 0.621371f);
      if (this->wind_gusts_kn_sensor_)
        this->wind_gusts_kn_sensor_->publish_state(gusts_kmh * 0.539957f);
    }

    // Cloud cover (no conversion)
    if (this->cloud_cover_sensor_ && !c["cloud_cover"].isNull())
      this->cloud_cover_sensor_->publish_state(c["cloud_cover"].as<float>());

    // Pressure (hPa from API)
    if (!c["surface_pressure"].isNull()) {
      float pressure_hpa = c["surface_pressure"].as<float>();
      if (this->pressure_hpa_sensor_)
        this->pressure_hpa_sensor_->publish_state(pressure_hpa);
      if (this->pressure_mmhg_sensor_)
        this->pressure_mmhg_sensor_->publish_state(pressure_hpa * 0.750062f);
    }

    // Weather code
    if (!c["weather_code"].isNull()) {
      int code = c["weather_code"].as<int>();
      if (this->weather_code_sensor_)
        this->weather_code_sensor_->publish_state(static_cast<float>(code));
      if (this->weather_description_sensor_)
        this->weather_description_sensor_->publish_state(wmo_description(code));
    }

    // Is day (no conversion)
    if (this->is_day_sensor_ && !c["is_day"].isNull())
      this->is_day_sensor_->publish_state(c["is_day"].as<float>());

    // Update time (ISO 8601 string from API, e.g. "2024-04-07T12:30:00")
    if (this->update_time_sensor_ && !c["time"].isNull())
      this->update_time_sensor_->publish_state(c["time"].as<std::string>());
    
    // Update timestamp (current Unix epoch time)
    if (this->update_timestamp_sensor_) {
      time_t now = time(nullptr);
      this->update_timestamp_sensor_->publish_state(static_cast<float>(now));
    }

    ESP_LOGI(TAG, "Sensors updated (time: %s)",
             !c["time"].isNull() ? c["time"].as<const char *>() : "?");
    return true;
  });

  if (!ok) {
    ESP_LOGW(TAG, "Failed to parse JSON response");
  }
}

// ── WMO weather code → human-readable description ────────────────────────────

const char *OpenMeteoComponent::wmo_description(int code) {
  switch (code) {
    case 0:  return "Clear sky";
    case 1:  return "Mainly clear";
    case 2:  return "Partly cloudy";
    case 3:  return "Overcast";
    case 45: return "Fog";
    case 48: return "Icy fog";
    case 51: return "Light drizzle";
    case 53: return "Moderate drizzle";
    case 55: return "Dense drizzle";
    case 56: return "Light freezing drizzle";
    case 57: return "Heavy freezing drizzle";
    case 61: return "Slight rain";
    case 63: return "Moderate rain";
    case 65: return "Heavy rain";
    case 66: return "Light freezing rain";
    case 67: return "Heavy freezing rain";
    case 71: return "Slight snowfall";
    case 73: return "Moderate snowfall";
    case 75: return "Heavy snowfall";
    case 77: return "Snow grains";
    case 80: return "Slight rain showers";
    case 81: return "Moderate rain showers";
    case 82: return "Violent rain showers";
    case 85: return "Slight snow showers";
    case 86: return "Heavy snow showers";
    case 95: return "Thunderstorm";
    case 96: return "Thunderstorm with slight hail";
    case 99: return "Thunderstorm with heavy hail";
    default: return "Unknown";
  }
}

// ── Convert degrees to compass direction ─────────────────────────────────────

void OpenMeteoComponent::compass_direction(float degrees, const char **short_form, const char **long_form) {
  static const char *SHORT_DIRS[] = {
    "N", "NNE", "NE", "ENE",
    "E", "ESE", "SE", "SSE",
    "S", "SSW", "SW", "WSW",
    "W", "WNW", "NW", "NNW"
  };
  
  static const char *LONG_DIRS[] = {
    "North", "North-North-East", "North-East", "East-North-East",
    "East", "East-South-East", "South-East", "South-South-East",
    "South", "South-South-West", "South-West", "West-South-West",
    "West", "West-North-West", "North-West", "North-North-West"
  };
  
  // 16 directions = 360° / 16 = 22.5° per direction
  // Add 11.25° offset so N is centered on 0° (348.75° - 11.25°)
  int index = (int)((degrees + 11.25f) / 22.5f) % 16;
  
  if (short_form)
    *short_form = SHORT_DIRS[index];
  if (long_form)
    *long_form = LONG_DIRS[index];
}

// ── Determine if HTTP error should trigger retry ─────────────────────────────

bool OpenMeteoComponent::should_retry_http_error(int status_code) {
  // Retry on:
  // - 3xx redirects (earlier logs showed 301 failures)
  // - 429 rate limiting
  // - 5xx server errors
  // - 0 or negative (connection failures, timeouts)
  if (status_code <= 0)
    return true;  // Connection failure, timeout, etc.
  if (status_code >= 300 && status_code < 400)
    return true;  // Redirects
  if (status_code == 429)
    return true;  // Rate limit
  if (status_code >= 500 && status_code < 600)
    return true;  // Server errors
  
  return false;  // Don't retry 2xx success or 4xx client errors (except 429)
}

}  // namespace open_meteo
}  // namespace esphome
