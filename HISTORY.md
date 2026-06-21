# Project History

## February 2002: original development

Millennium Pong began as a C++ student assignment by Mirek Marcinkowski. The source records:

- created: February 12, 2002;
- last modified: February 24, 2002;
- version: 0.61 RC1.

The game developed through several surviving revisions, including versions 0.2 through 0.6 RC1. The final recovered line added working sound, transparent ball edges, collision fixes, centralized event handling, and elapsed-time-based updates.

## What the project became

The finished program is a local two-player Pong variation with independent controls, seven-point matches, paddle-influenced ball movement, periodic speed increases, bitmap score indicators, looping music, event effects, and a hand-built SDL audio mixer.

## Recovered snapshots

Two larger historical folders were compared during reconstruction:

- `pong` contains the newer February 24, 2002 v0.61 RC1 source and earlier revisions;
- `PongGold` contains an older February 16–17, 2002 v0.6 RC1 submission/package.

Those recovered working archives are not part of the public repository tip. The current source is the latest known variant.

## 2026: Visual Studio restoration

The project was migrated to Visual Studio 2022:

- a Format Version 12.00 solution and `v143` project were created;
- SDL 1.2 headers, import library, and runtime were restored;
- the obsolete `SDLmain.lib` entry-point dependency was removed;
- dead IniReg usage was removed;
- image-loading failures were made safe;
- debugger command and working-directory settings were added;
- Debug and Release Win32 builds were verified.

The restoration intentionally keeps the original single-file architecture and SDL 1.2 behavior.
