# Security Policy

Folly is unsupported legacy C++ using old libraries, raw pointers, custom file parsing, and historical binaries. It should not be treated as secure software.

## Safe use

- Run only trusted maps, configuration files, fonts, and images.
- Prefer an isolated environment when testing historical executables.
- Do not run binaries from unknown forks or issue attachments.
- Scan recovered archives and binaries before execution.

Ordinary crashes and correctness bugs may be reported publicly. Potential vulnerabilities that could affect other users should be reported privately through a contact method on the maintainer's GitHub profile.
