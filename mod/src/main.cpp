#include <windows.h>

#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <string>

#include "config.h"
#include "discord_ipc.h"
#include "game.h"
#include "symbols.h"

static std::wstring gameFolder;

static std::wstring Widen(const char* text) { return std::wstring(text, text + strlen(text)); }

static void Log(const char* format, ...) {
    static bool started = false;
    std::wstring path = gameFolder + Widen(GAME_FILE_PREFIX) + L".log";
    FILE* file = _wfopen(path.c_str(), started ? L"ab" : L"wb");
    if (!file) return;
    started = true;
    SYSTEMTIME now;
    GetLocalTime(&now);
    fprintf(file, "[%02d:%02d:%02d] ", now.wHour, now.wMinute, now.wSecond);
    va_list args;
    va_start(args, format);
    vfprintf(file, format, args);
    va_end(args);
    fputs("\r\n", file);
    fclose(file);
}

static Config LoadConfig() {
    Config config = DefaultConfig();
    std::wstring path = gameFolder + Widen(GAME_FILE_PREFIX) + L".json";
    if (FILE* file = _wfopen(path.c_str(), L"rb")) {
        std::string json;
        char buffer[4096];
        size_t read;
        while (json.size() < 65536 && (read = fread(buffer, 1, sizeof(buffer), file)) > 0) json.append(buffer, read);
        fclose(file);
        ApplyJson(json, config);
    }
    return config;
}

// ReadProcessMemory on ourselves: a stale pointer gives an error instead of crashing the game.
template <typename T> static bool ReadMemory(uintptr_t address, T& value) {
    SIZE_T read = 0;
    return ReadProcessMemory(GetCurrentProcess(), (const void*)address, &value, sizeof(value), &read)
        && read == sizeof(value);
}

static bool FindLayout(HMODULE exe, Layout& layout) {
    const IMAGE_DOS_HEADER* dos = (const IMAGE_DOS_HEADER*)exe;
    const IMAGE_NT_HEADERS* nt = (const IMAGE_NT_HEADERS*)((const char*)exe + dos->e_lfanew);
    for (int i = 0; i < GAME_BUILD_COUNT; i++) {
        const KnownBuild& build = GAME_BUILDS[i];
        if (build.timestamp == nt->FileHeader.TimeDateStamp && build.imageSize == nt->OptionalHeader.SizeOfImage) {
            layout = build.layout;
            Log("Game version %s recognized.", build.version);
            return true;
        }
    }
    // Wine's own dbghelp needs more than 10 GB of memory for these symbols.
    if (GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "wine_get_version")) {
        Log("Unknown game version: location and hearts are disabled under Wine.");
        return false;
    }
    Symbols symbols(exe);
    if (!symbols.IsLoaded()) {
        Log("Unknown game version and no usable debug symbols: location and hearts are disabled.");
        return false;
    }
    layout.saveContext = symbols.Global("gSaveContext");
    layout.playState = symbols.Global("gPlayState");
    layout.gameMode = symbols.Field("SaveContext", L"gameMode");
    layout.scene = GAME_SCENE_FIELD ? symbols.Field("PlayState", GAME_SCENE_FIELD) : -1;
    bool found = layout.saveContext && layout.playState && layout.gameMode >= 0
        && (!GAME_SCENE_FIELD || layout.scene >= 0);
    Log(found ? "Game addresses read from the debug symbols."
              : "The debug folder does not match this game version: location and hearts are disabled.");
    return found;
}

static bool TakeSnapshot(uintptr_t base, const Layout& layout, Snapshot& snapshot) {
    uintptr_t save = base + layout.saveContext;
    if (!ReadMemory(save + layout.gameMode, snapshot.gameMode) || !ReadMemory(base + layout.playState, snapshot.playState)
        || !ReadMemory(save, snapshot.save))
        return false;
    if (layout.scene >= 0 && snapshot.playState
        && !ReadMemory((uintptr_t)snapshot.playState + layout.scene, snapshot.scene))
        return false;
    // Do not publish a snapshot taken across a transition back to the menus.
    int32_t gameMode;
    uint64_t playState;
    return ReadMemory(save + layout.gameMode, gameMode) && ReadMemory(base + layout.playState, playState)
        && gameMode == snapshot.gameMode && playState == snapshot.playState;
}

static DWORD WINAPI PresenceThread(void*) {
    const DWORD KEEP_ALIVE_MS = 15000;
    HMODULE exe = GetModuleHandleW(nullptr);
    long long startTime = (long long)time(nullptr);
    Log("Discord presence started.");

    Layout layout = {};
    bool hasLayout = FindLayout(exe, layout);
    DiscordIpc discord;
    std::string lastDetails, lastState;
    ULONGLONG lastSent = 0;
    bool waitingLogged = false;

    while (true) {
        Config config = LoadConfig();
        if (!discord.IsConnected()) {
            lastSent = 0;
            if (discord.Connect(config.clientId)) {
                Log("Connected to Discord.");
                waitingLogged = false;
            } else if (!waitingLogged) {
                Log("Waiting for Discord.");
                waitingLogged = true;
            }
        }
        if (discord.IsConnected()) {
            Snapshot snapshot;
            bool readable = !hasLayout || TakeSnapshot((uintptr_t)exe, layout, snapshot);
            // During a transition, keep what is displayed until the next read.
            if (readable || lastSent == 0) {
                Status status;
                if (hasLayout && readable) status = Describe(snapshot);
                if (status.details.empty()) status.details = config.details;
                if (status.state.empty()) status.state = config.state;
                bool changed = status.details != lastDetails || status.state != lastState;
                if (lastSent == 0 || changed || GetTickCount64() - lastSent >= KEEP_ALIVE_MS) {
                    if (discord.SetActivity(config, status.details, status.state, startTime)) {
                        if (status.details != lastDetails) Log("Displayed: %s", status.details.c_str());
                        lastDetails = status.details;
                        lastState = status.state;
                        lastSent = GetTickCount64();
                    } else {
                        Log("Connection to Discord lost.");
                    }
                }
            }
        }
        Sleep((DWORD)config.intervalSeconds * 1000);
    }
}

static bool IsGameProcess() {
    wchar_t path[MAX_PATH];
    DWORD length = GetModuleFileNameW(nullptr, path, MAX_PATH);
    if (length == 0 || length >= MAX_PATH) return false;
    std::wstring full(path, length);
    size_t slash = full.find_last_of(L"\\/");
    gameFolder = full.substr(0, slash + 1);
    std::wstring name = full.substr(slash + 1);
    for (wchar_t& c : name)
        if (c >= L'A' && c <= L'Z') c = (wchar_t)(c + 32);
    return name.find(Widen(GAME_EXE)) != std::wstring::npos;
}

BOOL WINAPI DllMain(HINSTANCE instance, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(instance);
        // The thread only starts running once Windows has finished loading the game.
        if (IsGameProcess()) {
            HANDLE thread = CreateThread(nullptr, 0, PresenceThread, nullptr, 0, nullptr);
            if (thread) CloseHandle(thread);
        }
    }
    return TRUE;
}
