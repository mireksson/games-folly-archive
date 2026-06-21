# Public Release Checklist

## Blocking dependency checks

- [ ] Remove `cpp/Bin/verdana.ttf` and configure a redistributable replacement font.
- [ ] Verify exact SDL, SDL_ttf, FreeType, and zlib versions.
- [ ] Include all required third-party license notices.
- [ ] Confirm redistribution rights for bundled DLLs and import libraries.
- [ ] Decide whether historical executables belong in Git history or only in an archival release.
- [ ] Review all branches, not only the default branch.

## Repository hygiene

- [x] Normalize the project directory to lowercase `cpp`.
- [x] Remove hard-coded private `D:\Projects\...` paths.
- [ ] Remove or ignore `cpp/tree.txt`.
- [ ] Remove tracked `.vcxproj.user` state.
- [ ] Remove generated build output and debug databases.
- [ ] Review `.git.commands.txt` and `.git.repository.local.create.cmd` deletions.
- [ ] Search history for credentials, private paths, and personal information.
- [ ] Decide whether old executables should be removed from Git history.
- [ ] Scan historical binaries before publishing.

## Documentation

- [x] Add a public README.
- [x] Add project history.
- [x] Add build instructions.
- [x] Add contribution guidance.
- [x] Add a code of conduct.
- [x] Add a security policy.
- [x] Add third-party notices.
- [x] Add an MIT license for project-owned work.
- [ ] Add a screenshot or short recording.

## Verification

- [ ] Build `Debug | Win32` from a fresh clone.
- [ ] Test movement, camera tracking, wolf navigation, and shutdown.
- [ ] Test `Release | Win32`, or document that it is unsupported.
- [ ] Verify operation with the replacement font.
- [ ] Inspect the exact commit from a fresh unauthenticated clone.
- [ ] Confirm GitHub displays only one lowercase `cpp` directory.
