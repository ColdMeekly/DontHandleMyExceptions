#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

BOOL APIENTRY _DllMainCRTStartup( HMODULE hModule,
                       DWORD  ul_reason_for_call,
                       LPVOID lpReserved
                     )
{
    if (ul_reason_for_call != DLL_PROCESS_ATTACH)
        return TRUE;

    uintptr_t* setUnhandledExceptionFilter = reinterpret_cast<uintptr_t*>(SetUnhandledExceptionFilter);

    DWORD oldProtect = 0;
    VirtualProtect(setUnhandledExceptionFilter, sizeof(setUnhandledExceptionFilter), PAGE_EXECUTE_READWRITE, &oldProtect);
    *setUnhandledExceptionFilter = 0xC3C3C3C3C3C3C3C3;
    VirtualProtect(setUnhandledExceptionFilter, sizeof(setUnhandledExceptionFilter), oldProtect, &oldProtect);

    // Return FALSE to indicate that the DLL is to be unloaded immediately
    return TRUE;
}

