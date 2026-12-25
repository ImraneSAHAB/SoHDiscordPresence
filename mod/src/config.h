#pragma once
#include <string>

// Optional settings, read from a JSON file placed next to the game.
// Every key can be left out: the game's own defaults are used instead.
struct Config {
    std::string clientId;
    std::string details;
    std::string state;
    std::string largeImage;
    std::string largeText;
    std::string smallImage;
    std::string smallText;
    int intervalSeconds = 3;
};

// Applies the flat JSON object in `json` on top of `config`.
void ApplyJson(const std::string& json, Config& config);

std::string EscapeJson(const std::string& text);
