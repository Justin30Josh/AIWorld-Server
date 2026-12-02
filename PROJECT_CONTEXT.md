# AIWorld project context

Baseline: v0.1.0 (local development; owner reports working, 2026-12-02).
Goal: GTA San Andreas roleplay server with persistent characters, realistic economy, jobs, vehicle/motorcycle ownership and customization, and Philippine-inspired content.

## Environment
- Windows, project root `C:\AIWorld\server\Server`.
- open.mp 1.6.7.3218, Pawn 3.10.11 (Qawno), MySQL plugin R41-4, samp-bcrypt 0.4.1, XAMPP MariaDB 10.4.
- Local endpoint 127.0.0.1:7777; database `aiworld`. Start MySQL, compile `gamemodes/aiworld.pwn` (F5), then start `omp-server.exe`.
- `gamemodes/aiworld/core/settings.inc` holds local database credentials; keep it private. It defines MYSQL_HOST, MYSQL_USER, MYSQL_PASSWORD and MYSQL_DATABASE. `config.json` is local too; preserve it on patches.

## Current behavior (preserve unless explicitly changed)
- Launcher nickname is the account username. Register openly with a password or log in; no invitation codes. Different launcher names may have different accounts; no in-game account switching or username entry. Account ID remains fixed for a connection. One authenticated session per account.
- Maximum three characters per account (enforced by Pawn). Each has a distinct First_Last name, gender, age 18–80, and saved skin, cash, health, armor and location. Initial cash 5000, initial spawn Grove Street. Do not grant cash on reconnect.
- Native TextDraw character selector and paginated starter skin picker (99 curated civilian skins; four previews per page). Gang/faction uniforms excluded from starter catalog. One equipped skin per character; future clothing shops may allow changes.
- `/characters` or `/switchchar`: confirmation, save current character, return to same account's selector; no relogin. Requires alive/on foot, successful save, 15-second switch cooldown and 30 seconds since damage dealt/taken. Ownership is checked server-side.
- Autosave every 60 seconds and save on disconnect; preserve saved state when switching. No automatic inactive-account deletion.
- bcrypt password hashing, escaped SQL, callback session checks, authenticated spawning. Registration limit 2/IP/24h and 20/server/hour. Login limit 5/account/5min, 15/IP/5min, 60/server/min; kick after three incorrect verified passwords per connection. Lookup limit 12/IP/min and 60/server/min (in memory). Four outstanding bcrypt jobs, two workers, one-second submission gate, about 120-second auth deadline. DB-backed attempts survive restarts; expired records cleaned every five minutes. Shared IPs can hit limits; not a one-person identity check or DDoS defense.

## Source map
All paths below are relative to Server/.
- `gamemodes/aiworld.pwn`: main callbacks, includes, timers and commands. Retain forward bool declarations for ReserveAccountLookup, CanRegisterUsername and ReleaseCharacterName (warning 208 fix).
- `gamemodes/aiworld/account/`: account.inc, login.inc, registration.inc, security.inc (authentication, limits).
- `gamemodes/aiworld/character/`: character.inc (load/save), creation.inc, selection.inc, switch.inc.
- `gamemodes/aiworld/player/`: data.inc, spawn.inc.
- `gamemodes/aiworld/ui/selector.inc`: native TextDraw selector and appearance catalog.
- `gamemodes/aiworld/database/connection.inc`: MySQL connection; core/settings.inc is private.
- `database/aiworld.sql`: empty schema only. `database/upgrade_existing.sql`: existing-installation migration. Use new numbered migrations under database/migrations/ for later changes.

## Database (four tables)
- accounts: id, username (unique), password_hash, admin_level, created_at, last_login.
- characters: id, account_id (FK), character_name (unique), gender, age, skin, cash, health, armor, position_x/y/z, facing_angle, interior, virtual_world, created_at.
- account_registration_attempts: id, ip_address, attempted_at.
- account_login_attempts: id, account_id, ip_address, attempted_at.
Use actual SQL schema for types, defaults and indexes. Do not share live dumps, credentials or password hashes.

## Development workflow
- Local Git is the source history. Commit tested changes and tag stable versions. Share a source-only ZIP or relevant files plus this context and changelog; never assume chat memory or older uploads are current.
- Before edits, inspect current affected files. Return full new/modified files in a small patch ZIP with original relative paths, necessary SQL migration, installation and tests. Avoid rewriting unrelated working modules or shipping binaries. Keep explanations concise.
- Back up live DB before migrations; Git does not track player data or private local settings. Compile, test feature and regressions, then commit. No destructive database rebuild unless explicitly requested.
- Public release still needs threaded SQL, restricted DB credentials, network flood protection, server-authoritative economy and gameplay anti-cheat/combat-logging hardening. Localhost success is not a production security guarantee.

## Next work
HUD/notifications, inventory, economy/banking, jobs, vehicle ownership/fuel/keys/garages, motorcycle customization, clothing, factions and world content. Confirm requirements before implementing each module. No placeholder free vehicle spawning or unrelated test features.
