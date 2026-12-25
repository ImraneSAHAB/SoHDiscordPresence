// The game imports version.dll, and Windows looks for it next to the executable first.
// This file provides the same functions and hands every call to the real one in System32.
#include <windows.h>

static FARPROC Real(const char* name) {
    static const HMODULE module = [] {
        wchar_t path[MAX_PATH];
        UINT length = GetSystemDirectoryW(path, MAX_PATH);
        if (length == 0 || length + 13 > MAX_PATH) return (HMODULE)nullptr;
        lstrcatW(path, L"\\version.dll");
        return LoadLibraryW(path);
    }();
    return module ? GetProcAddress(module, name) : nullptr;
}

#define FORWARD(RESULT, NAME, PARAMETERS, ARGUMENTS)                      \
    extern "C" RESULT WINAPI Proxy_##NAME PARAMETERS {                    \
        typedef RESULT(WINAPI * Function) PARAMETERS;                     \
        static const Function function = (Function)(void*)Real(#NAME);    \
        if (function) return function ARGUMENTS;                          \
        SetLastError(ERROR_PROC_NOT_FOUND);                               \
        return 0;                                                         \
    }

FORWARD(BOOL, GetFileVersionInfoA, (LPCSTR a, DWORD b, DWORD c, LPVOID d),
        (a, b, c, d))
FORWARD(BOOL, GetFileVersionInfoW, (LPCWSTR a, DWORD b, DWORD c, LPVOID d),
        (a, b, c, d))
FORWARD(BOOL, GetFileVersionInfoExA, (DWORD a, LPCSTR b, DWORD c, DWORD d, LPVOID e),
        (a, b, c, d, e))
FORWARD(BOOL, GetFileVersionInfoExW, (DWORD a, LPCWSTR b, DWORD c, DWORD d, LPVOID e),
        (a, b, c, d, e))
FORWARD(DWORD, GetFileVersionInfoSizeA, (LPCSTR a, LPDWORD b),
        (a, b))
FORWARD(DWORD, GetFileVersionInfoSizeW, (LPCWSTR a, LPDWORD b),
        (a, b))
FORWARD(DWORD, GetFileVersionInfoSizeExA, (DWORD a, LPCSTR b, LPDWORD c),
        (a, b, c))
FORWARD(DWORD, GetFileVersionInfoSizeExW, (DWORD a, LPCWSTR b, LPDWORD c),
        (a, b, c))
FORWARD(DWORD, VerFindFileA, (DWORD a, LPCSTR b, LPCSTR c, LPCSTR d, LPSTR e, PUINT f, LPSTR g, PUINT h),
        (a, b, c, d, e, f, g, h))
FORWARD(DWORD, VerFindFileW, (DWORD a, LPCWSTR b, LPCWSTR c, LPCWSTR d, LPWSTR e, PUINT f, LPWSTR g, PUINT h),
        (a, b, c, d, e, f, g, h))
FORWARD(DWORD, VerInstallFileA, (DWORD a, LPCSTR b, LPCSTR c, LPCSTR d, LPCSTR e, LPCSTR f, LPSTR g, PUINT h),
        (a, b, c, d, e, f, g, h))
FORWARD(DWORD, VerInstallFileW, (DWORD a, LPCWSTR b, LPCWSTR c, LPCWSTR d, LPCWSTR e, LPCWSTR f, LPWSTR g, PUINT h),
        (a, b, c, d, e, f, g, h))
FORWARD(DWORD, VerLanguageNameA, (DWORD a, LPSTR b, DWORD c),
        (a, b, c))
FORWARD(DWORD, VerLanguageNameW, (DWORD a, LPWSTR b, DWORD c),
        (a, b, c))
FORWARD(BOOL, VerQueryValueA, (LPCVOID a, LPCSTR b, LPVOID* c, PUINT d),
        (a, b, c, d))
FORWARD(BOOL, VerQueryValueW, (LPCVOID a, LPCWSTR b, LPVOID* c, PUINT d),
        (a, b, c, d))
// Undocumented: its arguments are passed through as they are.
FORWARD(ULONG_PTR, GetFileVersionInfoByHandle, (ULONG_PTR a, ULONG_PTR b, ULONG_PTR c, ULONG_PTR d, ULONG_PTR e, ULONG_PTR f),
        (a, b, c, d, e, f))
