#pragma once
#include <windows.h>

#include <string>
#include <vector>

// Looks up globals and field offsets in the .pdb shipped with the game (debug folder).
// Used when the game build is not one whose addresses are already known.
class Symbols {
  public:
    explicit Symbols(HMODULE exe);
    ~Symbols();
    bool IsLoaded() const { return moduleBase != 0; }
    // Address of a global relative to the start of the executable, or 0.
    DWORD Global(const char* name);
    // Offset of a field inside a structure, or -1.
    int Field(const char* structure, const wchar_t* field);

  private:
    HMODULE exe;
    HMODULE dbghelp = nullptr;
    HANDLE session = nullptr;
    DWORD64 moduleBase = 0;
    DWORD previousOptions = 0;
};
