// Checks what is displayed for a given game memory, without Windows, Discord or the game.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

#include "../src/config.h"
#include "../src/game.h"

static int checks;

static void Equal(const std::string& expected, const std::string& actual) {
    checks++;
    if (expected == actual) return;
    std::printf("Expected \"%s\", got \"%s\"\n", expected.c_str(), actual.c_str());
    std::exit(1);
}

static Snapshot Playing(int scene, int16_t health = 40, int16_t capacity = 48) {
    Snapshot s;
    s.gameMode = 0;
    s.playState = 0x1234;
    s.scene = (int16_t)scene;
    std::memcpy(s.save + 0x2E, &capacity, sizeof(capacity));
    std::memcpy(s.save + 0x30, &health, sizeof(health));
    return s;
}

int main() {
    Equal("Kokiri Forest", Describe(Playing(0x55)).details);
    Equal("❤️ 2.5/3", Describe(Playing(0x55)).state);
    Equal("Hyrule Field", Describe(Playing(0x51)).details);
    Equal("Inside the Deku Tree", Describe(Playing(0x00)).details);
    Equal("Shadow Temple (Bongo Bongo)", Describe(Playing(0x18)).details);
    Equal("Outside Ganon's Castle", Describe(Playing(0x64)).details);

    // The age of Link must not change what is displayed.
    Snapshot s = Playing(0x43);
    for (int32_t age = 0; age < 2; age++) {
        std::memcpy(s.save + 0x04, &age, sizeof(age));
        Equal("Temple of Time", Describe(s).details);
    }

    const struct { int16_t raw; const char* shown; } hearts[] = {
        { 0, "💀 Game Over (0/3)" }, { 1, "❤️ 0.25/3" }, { 4, "❤️ 0.25/3" }, { 5, "❤️ 0.5/3" }, { 12, "❤️ 0.75/3" },
        { 16, "❤️ 1/3" }, { 48, "❤️ 3/3" },
    };
    for (auto& h : hearts) Equal(h.shown, Describe(Playing(0x51, h.raw)).state);
    Equal("❤️ 14.5/20", Describe(Playing(0x51, 232, 320)).state);
    // Impossible hearts mean that the save is not loaded.
    Equal("", Describe(Playing(0x51, 60, 48)).state);

    // The animated title screen has a scene and a PlayState but is not gameplay.
    s = Playing(0x51);
    for (int mode = 1; mode <= 2; mode++) {
        s.gameMode = mode;
        Equal("Main Menu", Describe(s).details);
        Equal("Title Screen", Describe(s).state);
    }
    s.gameMode = 3;
    Equal("End Credits", Describe(s).state);
    s.gameMode = -1;
    Equal("", Describe(s).details);
    s = Playing(0x51);
    s.playState = 0;
    Equal("Main Menu", Describe(s).details);

    // Every scene of the game has a name, debug rooms do not.
    for (int scene = -1; scene < 0x6E; scene++)
        Equal(scene >= 0 && scene <= 0x64 ? "named" : "unnamed",
              Describe(Playing(scene)).details.empty() ? "unnamed" : "named");

    Config config = DefaultConfig();
    ApplyJson("\xEF\xBB\xBF{ \"details\": \"A \\\"B\\\" \\\\ C\", \"hide_console\": true,\n \"check_interval_seconds\": 5 }", config);
    Equal("A \"B\" \\ C", config.details);
    Equal("5", std::to_string(config.intervalSeconds));
    Equal("Ocarina of Time", config.largeText);
    ApplyJson("{ \"details\": \"unfinished", config);
    Equal("A \"B\" \\ C", config.details);
    Equal("A \\\"B\\\" \\\\ C", EscapeJson(config.details));
    std::printf("Passed %d checks.\n", checks);
}
