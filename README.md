# DontHandleMyExceptions

A Windows DLL that prevents setting the UnhandledExceptionFilter by hooking and disabling the `SetUnhandledExceptionFilter` function.

## Overview

This library patches the `SetUnhandledExceptionFilter` Windows API function in memory to prevent external tools (such as debuggers) from setting custom unhandled exception handlers. The technique works by overwriting the function's entry point with return instructions (`0xC3`), effectively making the function a no-op.

## Features

- Automatically hooks `SetUnhandledExceptionFilter` on DLL load
- Uses memory protection manipulation to safely patch the function
- Compatible with C++14 and Windows API
- Self-unloading DLL (returns FALSE from DllMain)

## Usage

1. Compile the project as a DLL
2. Load the DLL into your target process
3. The hook is automatically applied when the DLL is loaded
4. The DLL will immediately unload itself after applying the patch

## Technical Details

- **Language**: C++14
- **Platform**: Windows
- **Type**: Dynamic Link Library (DLL)
- **Hook Method**: Direct memory patching with VirtualProtect

## Build Requirements

- Visual Studio with C++14 support
- Windows SDK
- Target architecture: x86/x64

## Note

This technique is commonly used in anti-debugging scenarios and should be used responsibly and in accordance with applicable laws and terms of service.
