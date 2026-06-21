# Public Release Checklist

## Blocking dependency and asset checks

- [ ] Confirm authorship or redistribution rights for all bitmap assets.
- [ ] Confirm authorship or redistribution rights for all WAV assets.
- [ ] Verify the exact origin and version of `SDL.dll` and `SDL.lib`.
- [ ] Include or link all SDL LGPL notices and satisfy redistribution obligations.
- [ ] Decide whether uncertain historical media should be replaced before publication.
- [ ] Review all branches, not only the intended default branch.

## Repository hygiene

- [x] Keep the source directory consistently lowercase as `cpp`.
- [x] Remove obsolete IniReg and STLport runtime files from the public tip.
- [x] Remove the duplicate historical ZIP package from the public tip.
- [x] Remove empty stdout/stderr files.
- [x] Remove local repository-creation and push helper scripts.
- [x] Ignore generated VS2022 executables and debugging output.
- [x] Keep recovered working archives outside the public repository.
- [x] Remove the obsolete email address from current source and documentation.
- [ ] Search all Git history and branches for personal information and private paths.
- [ ] Decide whether removed historical binaries should also be purged from Git history.
- [ ] Scan every retained binary before publishing.

## Documentation

- [x] Add a public README and screenshot.
- [x] Add project history and build instructions.
- [x] Add contribution guidance and a code of conduct.
- [x] Add a security policy.
- [x] Add third-party notices.
- [x] Add an MIT license for project-owned work.

## Verification

- [x] Build `Debug | Win32` with Visual Studio 2022 and `v143`.
- [x] Build `Release | Win32` with Visual Studio 2022 and `v143`.
- [x] Launch the Debug build from `cpp/bin`.
- [x] Verify image loading and debugger working-directory configuration.
- [ ] Test both players, pause, new round, scoring, audio, and shutdown.
- [ ] Inspect the exact publication commit from a fresh clone.
- [ ] Confirm GitHub displays only one lowercase `cpp` directory.
