#pragma once
#include <cstdint>
#include <string>

#include "config.h"

// Everything that depends on the game. The rest of the mod is shared between the ports.

struct Layout {
    uint32_t saveContext; // gSaveContext, relative to the start of the executable
    uint32_t playState;   // gPlayState, relative to the start of the executable
    int32_t gameMode;     // SaveContext.gameMode
    int32_t scene;        // PlayState scene number, -1 when the game does not need it
};

struct KnownBuild {
    uint32_t timestamp; // PE header, identifies the exact build
    uint32_t imageSize;
    const char* version;
    Layout layout;
};

struct Snapshot {
    static const int SAVE_SIZE = 0x40;
    int32_t gameMode = -1;
    uint64_t playState = 0;
    int16_t scene = -1;
    unsigned char save[SAVE_SIZE] = {};
};

struct Status {
    std::string details; // empty: use the configured text
    std::string state;
};

extern const char* const GAME_EXE;         // part of the executable name, lower case
extern const char* const GAME_FILE_PREFIX; // name of the optional .json and of the .log
extern const wchar_t* const GAME_SCENE_FIELD; // PlayState field to resolve, or nullptr
extern const KnownBuild GAME_BUILDS[];
extern const int GAME_BUILD_COUNT;

Config DefaultConfig();
Status Describe(const Snapshot& snapshot);
