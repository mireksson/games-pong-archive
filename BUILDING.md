# Building Millennium Pong

## Expected environment

- Windows
- Visual Studio 2022 with **Desktop development with C++**
- MSVC `v143` platform toolset
- Windows 10 or later SDK
- `Win32` target

The project is not configured for x64, Linux, or macOS.

## Build and run

1. Open `cpp/Pong.sln`.
2. Select `Debug | Win32` or `Release | Win32`.
3. Build the `pong` project.
4. Press `F5`, or run the executable from `cpp/bin`.

The debugger uses `cpp/bin` as its working directory because the game loads `images` and `sound` through relative paths.

Outputs:

- Debug: `cpp/bin/pong-vs2022-debug.exe`
- Release: `cpp/bin/pong-vs2022.exe`

Generated executables and debugging files are ignored by Git.

## Dependencies

The repository currently includes SDL 1.2.15 headers, a 32-bit SDL import library, and a matching legacy `SDL.dll`.

The migrated program uses a normal C++ `main()` entry point and does not require the obsolete `SDLmain.lib` startup shim.

## Original project

`cpp/pong.dsp` and `cpp/pong.dsw` are preserved as historical Visual C++ 6 project files. They are not required for the Visual Studio 2022 build.
