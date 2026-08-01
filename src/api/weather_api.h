#pragma once
#include <Arduino.h>
#include <vector>

struct WeatherCurrent {
    int temperature = 0;
    String symbol;
    String description;
};

struct ForecastEntry {
    String time;
    int temperature = 0;
    String symbol;
    String description;
    float precipitationProbability = 0.0f;
    String precipitationType;
};

struct WeatherData {
    bool valid = false;
    WeatherCurrent current;
    std::vector<ForecastEntry> forecast;
};

// Fetches and parses the weather API. Returns valid=false on any failure
// (network error, timeout, or malformed JSON).
WeatherData fetchWeather();

// Returns true if any forecast entry within the next `hours` has
// precipitationType == "rain" and probability > 0 (soft threshold as
// specified: warn as early as possible rather than too late).
bool willRainSoon(const WeatherData &data, int hours = 8);
