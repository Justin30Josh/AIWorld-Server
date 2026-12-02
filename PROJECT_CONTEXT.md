# AIWorld project context

Gameplay baseline: v0.1.0 (owner reports working on 2026-12-02). Tooling cleanup follows that tag; see CHANGELOG.md and Git history. This file describes the intended current build; inspect actual source before editing. No production deployment yet.

Goal: GTA San Andreas roleplay with persistent characters, realistic progression, Philippine-inspired vehicles, motorcycles, environments and clean modern interfaces.

## Environment
- Windows, root `C:\AIWorld\server\Server`; open.mp 1.6.7.3218, Pawn 3.10.11/Qawno, MySQL R41-4, samp-bcrypt 0.4.1, XAMPP MariaDB 10.4.
- Local endpoint 127.0.0.1:7777; database `aiworld`. Start MySQL, compile `gamemodes/aiworld.pwn` (F5), start `omp-server.exe`. No extra client mods required for current UI.
- Private `gamemodes/aiworld/core/settings.inc` defines MYSQL_HOST, MYSQL_USER, MYSQL_PASSWORD and MYSQL_DATABASE. `settings.example.inc` is a safe local-development template only. `config.json` is private local configuration. Preserve both actual local files on patches.

## Locked behavior (preserve unless explicitly changed)
- Launcher nickname is account username (3–24 valid characters). New nickname registers with a password; existing nickname logs in. Password length 8–64. No invitation, mandatory email or account switching/username entry in game. Different launcher nicknames may have different accounts, subject to throttles; no permanent IP/device lock. One active authenticated session per account. Account identity fixed until disconnect; server uses temporary names in menus, then character name in-world. New account and character names cannot collide across namespaces.
- Up to three characters per account (Pawn limit, not database constraint). First_Last, letters only, one underscore, 3–24 characters; Male/Female, age 18–80; separate saved appearance, cash, health, armor and position. Starting cash 5000 only for newly created character; Grove Street temporary initial spawn. No grant on reconnect.
- Current native TextDraw character selector and paginated starter skin picker: 60 male + 39 female curated starter skins, four previews/page. Gang/faction/job uniforms intended to be excluded; catalog can be audited further. One equipped skin per character; changing clothing through shops/wardrobe is future work.
- `/characters` or `/switchchar` returns to same account's selector without relogging: confirm, save, release displayed name, reset character state, enter isolated spectator world. Alive/on foot, successful save, 15-second switch cooldown and 30 seconds since dealing/receiving damage. Resume label is for the last played character in this connection. Server validates ownership.
- Save every 60 seconds and on disconnect/switch; preserve current progress. No automatic account/character deletion; inactivity cleanup deferred. No in-game account switching.
- bcrypt, escaped SQL, connection-session checks for delayed callbacks, guarded spawn. Registration 2 valid-length submissions/IP/24h and 20/server/hour. Login 5/account/5min, 15/IP/5min, 60/server/min; three incorrect verified passwords ends the connection. Lookup 12/IP/min and 60/server/min (RAM fixed minute windows). Four outstanding bcrypt jobs, two worker threads, one-second submission gate, 120-second auth deadline (5s timer granularity). Database attempts survive reconnect/restart; expired rows cleaned every five minutes. Shared IPs may hit limits. Not a DDoS defense or proof of one human per account.

## Source map
- `gamemodes/aiworld.pwn`: callbacks, includes, timers and commands. Keep forward bool declarations for ReserveAccountLookup, CanRegisterUsername and ReleaseCharacterName (warning 208 fix).
- `gamemodes/aiworld/account/`: account.inc, login.inc, registration.inc, security.inc. No session.inc needed.
- `gamemodes/aiworld/character/`: character.inc, creation.inc, selection.inc, switch.inc.
- `gamemodes/aiworld/player/`: data.inc, spawn.inc.
- `gamemodes/aiworld/ui/selector.inc`: current native TextDraw selector and starter skin catalog.
- `gamemodes/aiworld/database/connection.inc`: MySQL connection.

## Database (four tables)
- accounts: id, username unique, password_hash, admin_level, created_at, last_login.
- characters: id, account_id FK, character_name unique, gender, age, skin, cash, health, armor, position_x/y/z, facing_angle, interior, virtual_world, created_at.
- account_registration_attempts: id, ip_address, attempted_at.
- account_login_attempts: id, account_id, ip_address, attempted_at.
- `database/aiworld.sql` is the authoritative **empty schema only**. Never replace it with a live dump. `database/upgrade_existing.sql` is the historical non-destructive rate-limit migration. New migrations: `database/migrations/NNN_description.sql`; update full schema too. No SQL execution required for tooling-only updates. Private backups of live data must stay outside source and Git.

## Git and patch workflow
- Local Git `main`, original baseline tag v0.1.0 retained; no remote required. `.gitignore` is a source allowlist; `.gitattributes` normalizes line endings. `AIWorld_Tools.bat` is the beginner-friendly menu; option 1 commits tested changes and exports `../AIWorld_Source.zip`, option 2 exports clean committed code, option 3 status, option 4 history, option 5 exit. `Export_Source.bat` exports only and refuses dirty source. Helpers use Git Bash included with Git for Windows; no PowerShell execution policy changes.
- Before modifying, inspect latest affected files, not assumptions from earlier chats. Provide only full new/modified files in patch ZIP, original relative paths, required migration (if any), updated PROJECT_CONTEXT.md and CHANGELOG.md, concise install and regression tests. Avoid server binaries or rewriting unrelated code.
- Apply patch, compile, test, then save with option 1. Exported source excludes .git, binaries, private settings, and live DB records. Basic guard checks common dumps and hashes; manually review source for secrets. No automatic destructive reset, no GitHub upload. Keep private backups for live database and local settings separately. `git archive` exports committed code only; the menu blocks exporting dirty code.
- Public release needs threaded SQL, least-privilege DB credentials, network protection, server-authoritative economy, gameplay anti-cheat/combat-logging hardening and load testing. This is a localhost foundation.

## Next phase: UI stabilization (not implemented yet)
- User screenshots: connection chat overlaps top-left title/account area; native F1 SA-MP Keys dialog obscures selector/game; font feels bulky, spacing and style inconsistent; login background bright. Existing layout must remain unchanged in tooling-only cleanup.
- Aim for modern clean Philippine RP identity, restrained palette, readable native fonts, centered safe layout and aligned slot cards, no essential text in chat area, coherent skin picker and switching confirmation. Prefer dedicated calm preview camera/scene; verify 16:9 and other resolutions. Native client overlays are not necessarily server-controllable; F1 help is client-side, F7 toggles chat. Keep masked native password dialog and secure auth flow; do not promise web-style editable inputs with TextDraws alone. No account switch UI. Review skin catalog and respect faction exclusions if adjusted.
- UI comes before gameplay modules. Once approved: player HUD/notifications, inventory, economy/banking, jobs, vehicle ownership/fuel/keys/garages, motorcycle customization, clothing, factions, Philippine-inspired world. No placeholder free vehicle spawning or unrelated test features.
