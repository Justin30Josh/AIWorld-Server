# AIWorld changelog

## v0.1.0 - 2026-12-02 (baseline)
- Local open.mp server and MariaDB integration; modular Pawn source.
- Launcher-based registration/login with bcrypt; fixed account identity during connection.
- Three character slots, roleplay names, native character selector, expanded civilian starter skins and in-game character switching.
- Persistent character data, autosave and switch/save validation.
- Persistent registration/login throttles, bounded auth jobs, lookup throttles and authentication deadlines.
- Removed invitations, in-game account switching and obsolete sample files.
- Added three bool forward declarations to resolve warning 208.
- Rebuilt empty four-table schema during local setup. Owner reports current build working; full production security and load tests remain outstanding.

## Unreleased
- Establish local Git history, source-only sharing and patch-based workflow.
- Add future features only after requirements and regression checks.

For each update record the version/date, changed modules, database migration, behavior changes, tests and remaining issues.
