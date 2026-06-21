# Millennium Pong

Millennium Pong is a small two-player C++ game originally written in February 2002 as a student project. It uses SDL 1.2 for software-rendered graphics, keyboard input, timing, and audio.

This repository preserves the original Visual C++ 6 project and the work required to build and run it with Visual Studio 2022. It is published as personal software archaeology rather than as a modern game framework.

![Millennium Pong running on Windows](docs/millennium-pong.png)

## What it demonstrates

- a complete real-time game loop;
- two-player keyboard controls;
- sprite drawing and color-key transparency;
- ball, wall, and paddle collision handling;
- paddle movement influencing the ball trajectory;
- gradual ball-speed increases;
- score display using bitmap markers;
- SDL audio mixing through a callback;
- elapsed-time-based updates instead of fixed loop delays;
- restoration of a Visual C++ 6 project for a current compiler.

## Controls

| Key | Action |
| --- | --- |
| `A` / `Z` | Move the left paddle up/down |
| `P` / `L` | Move the right paddle up/down |
| `F5` | Pause |
| `Home` | Start a new round |
| `Esc` | Quit |

## History

The project was created on February 12, 2002. The surviving source identifies itself as version **0.61 RC1**, last modified on February 24, 2002.

In 2026, the project was recovered, compared with older archived snapshots, and migrated to Visual Studio 2022 while retaining its original SDL 1.2 architecture and behavior.

See [HISTORY.md](HISTORY.md) for more detail.

## Repository status

- Historical personal/student project.
- Windows and 32-bit (`Win32`) only.
- Builds with Visual Studio 2022 and the `v143` toolset.
- Uses SDL 1.2.15-era headers and a legacy 32-bit SDL runtime.
- Preserves the original Visual C++ 6 project files.
- Not intended as production-ready or secure software.

## Layout

```text
cpp/
  bin/
    images/          Runtime bitmap assets
    sound/           Runtime WAV assets
    SDL.dll          Legacy SDL runtime
  SDL/               SDL 1.2 headers and import library
  main.cpp           Game implementation
  Pong.sln           Visual Studio 2022 solution
  pong.vcxproj       Visual Studio 2022 project
  pong.dsp/.dsw      Original Visual C++ 6 project files
```

## Building

See [BUILDING.md](BUILDING.md).

## Licensing

Project-owned source and assets are released under the [MIT License](LICENSE).

SDL and any third-party material retain their original licenses. The provenance and redistribution status of the historical bitmap and audio assets should be confirmed before declaring the public release complete. See [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) and [PUBLIC_RELEASE_CHECKLIST.md](PUBLIC_RELEASE_CHECKLIST.md).

## Contributing

Focused restoration, documentation, and compatibility fixes are welcome. See [CONTRIBUTING.md](CONTRIBUTING.md).
