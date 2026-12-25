#pragma once
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>

template <typename T> T ReadAt(const unsigned char* data, int offset) {
    T value;
    std::memcpy(&value, data + offset, sizeof(value));
    return value;
}

// `quarters` is the number of quarter hearts shown by the HUD.
inline std::string FormatHearts(int quarters, int maximum) {
    if (quarters <= 0) return "💀 Game Over (0/" + std::to_string(maximum) + ")";
    static const char* const fractions[] = { "", ".25", ".5", ".75" };
    return "❤️ " + std::to_string(quarters / 4) + fractions[quarters % 4] + "/" + std::to_string(maximum);
}

inline bool ValidHearts(int health, int capacity) {
    return capacity >= 16 && capacity <= 320 && capacity % 16 == 0 && health >= 0 && health <= capacity;
}
