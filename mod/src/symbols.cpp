#include "symbols.h"

#include <dbghelp.h>

#include <cstring>

namespace {
decltype(&::SymGetOptions) pSymGetOptions;
decltype(&::SymSetOptions) pSymSetOptions;
decltype(&::SymInitializeW) pSymInitializeW;
decltype(&::SymCleanup) pSymCleanup;
decltype(&::SymLoadModuleExW) pSymLoadModuleExW;
decltype(&::SymFromName) pSymFromName;
decltype(&::SymGetTypeFromName) pSymGetTypeFromName;
decltype(&::SymGetTypeInfo) pSymGetTypeInfo;

template <typename T> bool Load(HMODULE module, const char* name, T& function) {
    function = (T)(void*)GetProcAddress(module, name);
    return function != nullptr;
}

struct SymbolBuffer {
    alignas(SYMBOL_INFO) unsigned char bytes[sizeof(SYMBOL_INFO) + 512] = {};
    SYMBOL_INFO* Get() {
        SYMBOL_INFO* info = (SYMBOL_INFO*)bytes;
        info->SizeOfStruct = sizeof(SYMBOL_INFO);
        info->MaxNameLen = 512;
        return info;
    }
};
}

Symbols::Symbols(HMODULE exe) : exe(exe) {
    dbghelp = LoadLibraryA("dbghelp.dll");
    if (!dbghelp || !Load(dbghelp, "SymGetOptions", pSymGetOptions)
        || !Load(dbghelp, "SymSetOptions", pSymSetOptions) || !Load(dbghelp, "SymInitializeW", pSymInitializeW)
        || !Load(dbghelp, "SymCleanup", pSymCleanup) || !Load(dbghelp, "SymLoadModuleExW", pSymLoadModuleExW)
        || !Load(dbghelp, "SymFromName", pSymFromName) || !Load(dbghelp, "SymGetTypeFromName", pSymGetTypeFromName)
        || !Load(dbghelp, "SymGetTypeInfo", pSymGetTypeInfo))
        return;

    wchar_t path[MAX_PATH];
    DWORD length = GetModuleFileNameW(exe, path, MAX_PATH);
    if (length == 0 || length >= MAX_PATH) return;
    std::wstring folder(path);
    folder.resize(folder.find_last_of(L"\\/"));

    // A private session handle keeps this apart from the game's own crash handler,
    // which opens its session with the handle of the process.
    session = (HANDLE)this;
    // Exact .pdb match only, no symbol server and no error dialog.
    previousOptions = pSymGetOptions();
    pSymSetOptions(SYMOPT_UNDNAME | SYMOPT_FAIL_CRITICAL_ERRORS | SYMOPT_EXACT_SYMBOLS
                   | SYMOPT_NO_PROMPTS);
    if (!pSymInitializeW(session, (folder + L";" + folder + L"\\debug").c_str(), FALSE)) {
        session = nullptr;
        pSymSetOptions(previousOptions);
    } else {
        const IMAGE_DOS_HEADER* dos = (const IMAGE_DOS_HEADER*)exe;
        const IMAGE_NT_HEADERS* nt = (const IMAGE_NT_HEADERS*)((const char*)exe + dos->e_lfanew);
        moduleBase = pSymLoadModuleExW(session, nullptr, path, nullptr, (DWORD64)exe, nt->OptionalHeader.SizeOfImage,
                                       nullptr, 0);
    }
}

Symbols::~Symbols() {
    if (session) {
        pSymCleanup(session);
        pSymSetOptions(previousOptions);
    }
    if (dbghelp) FreeLibrary(dbghelp);
}

DWORD Symbols::Global(const char* name) {
    SymbolBuffer buffer;
    SYMBOL_INFO* info = buffer.Get();
    if (!moduleBase || !pSymFromName(session, name, info) || info->Address <= moduleBase) return 0;
    return (DWORD)(info->Address - moduleBase);
}

int Symbols::Field(const char* structure, const wchar_t* field) {
    SymbolBuffer buffer;
    SYMBOL_INFO* info = buffer.Get();
    if (!moduleBase || !pSymGetTypeFromName(session, moduleBase, structure, info)) return -1;
    DWORD count = 0;
    if (!pSymGetTypeInfo(session, moduleBase, info->TypeIndex, TI_GET_CHILDRENCOUNT, &count) || count == 0
        || count > 4096)
        return -1;
    std::vector<ULONG> storage(2 + count);
    TI_FINDCHILDREN_PARAMS* children = (TI_FINDCHILDREN_PARAMS*)storage.data();
    children->Count = count;
    children->Start = 0;
    if (!pSymGetTypeInfo(session, moduleBase, info->TypeIndex, TI_FINDCHILDREN, children)) return -1;
    for (DWORD i = 0; i < count; i++) {
        WCHAR* name = nullptr;
        if (!pSymGetTypeInfo(session, moduleBase, children->ChildId[i], TI_GET_SYMNAME, &name) || !name) continue;
        bool match = wcscmp(name, field) == 0;
        LocalFree(name);
        DWORD offset = 0;
        if (match && pSymGetTypeInfo(session, moduleBase, children->ChildId[i], TI_GET_OFFSET, &offset))
            return (int)offset;
    }
    return -1;
}
