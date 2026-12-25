#pragma once
#include <windows.h>

#include <string>

#include "config.h"

// Minimal client for Discord's local IPC pipe (\\.\pipe\discord-ipc-N).
class DiscordIpc {
  public:
    ~DiscordIpc() { Close(); }
    bool IsConnected() const { return pipe != INVALID_HANDLE_VALUE; }
    bool Connect(const std::string& clientId);
    bool SetActivity(const Config& config, const std::string& details, const std::string& state, long long startTime);
    void Close();

  private:
    bool WriteFrame(int opcode, const std::string& json);
    bool ReadFrame(int& opcode, std::string& payload);
    bool ReadExactly(void* data, DWORD size);

    HANDLE pipe = INVALID_HANDLE_VALUE;
    unsigned nonce = 0;
};
