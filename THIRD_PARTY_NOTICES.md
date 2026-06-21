# Third-Party Material

The MIT license in this repository applies only to material owned by the Millennium Pong author. Third-party components retain their original licenses.

## SDL

The repository contains SDL 1.2.15 headers under `cpp/SDL`, a 32-bit import library under `cpp/SDL/Lib`, and `cpp/bin/SDL.dll`.

The bundled SDL headers identify SDL as licensed under the GNU Lesser General Public License version 2.1 or later. Their copyright and license notices must be retained. Before public release, verify the precise provenance of the import library and DLL and the applicable LGPL source/relocation obligations.

## Bitmap and audio assets

The game uses bitmap artwork under `cpp/bin/images` and WAV audio under `cpp/bin/sound`.

These files were present in the recovered historical project, but their original creation sources are not documented in the surviving files. They should not be assumed to be covered by the project's MIT license until their authorship or redistribution rights are confirmed. If provenance cannot be established, replace them with clearly licensed equivalents before final publication.

## Removed historical binaries

The recovered repository originally contained an old game executable, IniReg and STLport DLLs, and a duplicate ZIP package. They are not required by the restored Visual Studio 2022 build and have been removed from the public working tree. They remain part of local Git history unless that history is rewritten.
