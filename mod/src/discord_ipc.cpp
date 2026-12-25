#include "discord_ipc.h"

#include <cstring>

enum { OP_HANDSHAKE = 0, OP_FRAME = 1, OP_CLOSE = 2 };

void DiscordIpc::Close() {
    if (pipe != INVALID_HANDLE_VALUE) CloseHandle(pipe);
    pipe = INVALID_HANDLE_VALUE;
}

bool DiscordIpc::WriteFrame(int opcode, const std::string& json) {
    int header[2] = { opcode, (int)json.size() };
    std::string frame((const char*)header, sizeof(header));
    frame += json;
    DWORD written = 0;
    return WriteFile(pipe, frame.data(), (DWORD)frame.size(), &written, nullptr) && written == frame.size();
}

bool DiscordIpc::ReadExactly(void* data, DWORD size) {
    char* cursor = (char*)data;
    while (size > 0) {
        DWORD read = 0;
        if (!ReadFile(pipe, cursor, size, &read, nullptr) || read == 0) return false;
        cursor += read;
        size -= read;
    }
    return true;
}

bool DiscordIpc::ReadFrame(int& opcode, std::string& payload) {
    int header[2];
    if (!ReadExactly(header, sizeof(header))) return false;
    if (header[1] < 0 || header[1] > 1024 * 1024) return false;
    opcode = header[0];
    payload.assign((size_t)header[1], '\0');
    return header[1] == 0 || ReadExactly(&payload[0], (DWORD)header[1]);
}

bool DiscordIpc::Connect(const std::string& clientId) {
    Close();
    for (int i = 0; i < 10; i++) {
        std::string name = "\\\\.\\pipe\\discord-ipc-" + std::to_string(i);
        pipe = CreateFileA(name.c_str(), GENERIC_READ | GENERIC_WRITE, 0, nullptr, OPEN_EXISTING, 0, nullptr);
        if (pipe == INVALID_HANDLE_VALUE) continue;
        int opcode = -1;
        std::string reply;
        if (WriteFrame(OP_HANDSHAKE, "{\"v\":1,\"client_id\":\"" + EscapeJson(clientId) + "\"}")
            && ReadFrame(opcode, reply) && opcode == OP_FRAME)
            return true;
        Close();
    }
    return false;
}

static void AddField(std::string& object, const char* key, const std::string& value) {
    if (value.empty()) return;
    if (!object.empty()) object += ',';
    object += '"';
    object += key;
    object += "\":\"" + EscapeJson(value) + "\"";
}

bool DiscordIpc::SetActivity(const Config& config, const std::string& details, const std::string& state,
                             long long startTime) {
    if (!IsConnected()) return false;
    std::string assets, activity;
    AddField(assets, "large_image", config.largeImage);
    AddField(assets, "large_text", config.largeText);
    AddField(assets, "small_image", config.smallImage);
    AddField(assets, "small_text", config.smallText);
    AddField(activity, "details", details);
    AddField(activity, "state", state);
    if (!activity.empty()) activity += ',';
    activity += "\"timestamps\":{\"start\":" + std::to_string(startTime) + "}";
    if (!assets.empty()) activity += ",\"assets\":{" + assets + "}";

    std::string json = "{\"cmd\":\"SET_ACTIVITY\",\"args\":{\"pid\":" + std::to_string(GetCurrentProcessId())
        + ",\"activity\":{" + activity + "}},\"nonce\":\"" + std::to_string(++nonce) + "\"}";
    int opcode = -1;
    std::string reply;
    if (WriteFrame(OP_FRAME, json) && ReadFrame(opcode, reply) && opcode != OP_CLOSE) return true;
    Close();
    return false;
}
