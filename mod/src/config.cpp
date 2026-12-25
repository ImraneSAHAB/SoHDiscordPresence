#include "config.h"

#include <cctype>
#include <cstdio>
#include <cstdlib>

static size_t SkipSpaces(const std::string& s, size_t i) {
    while (i < s.size() && std::isspace((unsigned char)s[i])) i++;
    return i;
}

// Reads the string that starts at the opening quote `i` and moves `i` past the closing one.
static bool ReadString(const std::string& s, size_t& i, std::string& out) {
    if (i >= s.size() || s[i] != '"') return false;
    out.clear();
    for (i++; i < s.size(); i++) {
        if (s[i] == '"') {
            i++;
            return true;
        }
        if (s[i] == '\\' && i + 1 < s.size()) {
            char c = s[++i];
            if (c == 'n') out += '\n';
            else if (c == 't') out += '\t';
            else if (c == 'r') out += '\r';
            else out += c;
        } else {
            out += s[i];
        }
    }
    return false;
}

void ApplyJson(const std::string& json, Config& config) {
    size_t i = json.find('{');
    if (i == std::string::npos) return;
    i++;
    while (true) {
        i = SkipSpaces(json, i);
        if (i < json.size() && json[i] == ',') {
            i++;
            continue;
        }
        std::string key, value;
        if (!ReadString(json, i, key)) return;
        i = SkipSpaces(json, i);
        if (i >= json.size() || json[i] != ':') return;
        i = SkipSpaces(json, i + 1);
        bool isString = i < json.size() && json[i] == '"';
        if (isString) {
            if (!ReadString(json, i, value)) return;
        } else {
            while (i < json.size() && json[i] != ',' && json[i] != '}' && !std::isspace((unsigned char)json[i]))
                value += json[i++];
        }

        if (key == "check_interval_seconds") {
            int seconds = std::atoi(value.c_str());
            if (seconds >= 1 && seconds <= 3600) config.intervalSeconds = seconds;
        } else if (isString) {
            if (key == "client_id") config.clientId = value;
            else if (key == "details") config.details = value;
            else if (key == "state") config.state = value;
            else if (key == "large_image") config.largeImage = value;
            else if (key == "large_text") config.largeText = value;
            else if (key == "small_image") config.smallImage = value;
            else if (key == "small_text") config.smallText = value;
        }
    }
}

std::string EscapeJson(const std::string& text) {
    std::string out;
    for (char c : text) {
        if (c == '"' || c == '\\') {
            out += '\\';
            out += c;
        } else if ((unsigned char)c < 0x20) {
            char buffer[8];
            std::snprintf(buffer, sizeof(buffer), "\\u%04x", c);
            out += buffer;
        } else {
            out += c;
        }
    }
    return out;
}
