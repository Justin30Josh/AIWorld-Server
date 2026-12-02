# AIWorld changelog

## Unreleased - 2026-12-02 (tooling and schema hygiene)
- Preserved the original v0.1.0 Git commit/tag and existing gameplay code; no gameplay/UI redesign or security-rule change.
- Restored the clean four-table schema and historical rate-limit migration after detecting a live data dump replacing the schema. Live MariaDB untouched.
- Added AIWorld_Tools.bat menu, checked source export, source-sharing safeguards, tracked helper scripts, .gitattributes and safe settings example. No GitHub required.
- Replaced outdated installation notes and refreshed project context with agreed UI requirements and known client-overlay limitations.
- Full package excludes old backup archive, generated AMX/XML and logs; keeps runtime dependencies and local settings. Compile before starting.
- UI visual polish remains next; Windows helper/compilation and in-game regression testing are required on the owner's PC.

## v0.1.0 - 2026-12-02 (stable gameplay baseline)
- Local open.mp and MariaDB integration; modular Pawn source.
- Launcher registration/login with bcrypt; fixed account identity for connection, no invitations or in-game account switching.
- Three character slots, roleplay names, native selector, 99 curated civilian starter skins and in-game character switching.
- Character persistence, autosave and switch/save validation.
- Persistent registration/login throttles, bounded authentication jobs, lookup throttles and deadlines.
- Added three bool forward declarations to resolve warning 208. Removed obsolete session.inc from active code.
- Four-table clean schema. Owner reports build working; public deployment security and load tests outstanding.

For each future patch record behavior changes, changed modules, SQL migration if any, tests and known limitations. Tag stable gameplay releases only after testing.
