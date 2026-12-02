AIWorld - Locked account session / character switching update

INSTALL (existing server)
1. Stop open.mp. Export your LIVE aiworld database in phpMyAdmin and back up the Server folder.
2. Keep the backup outside the new Server folder. Extract this archive to C:\AIWorld\server\ so that Server\omp-server.exe exists.
   Prefer replacing the old Server folder with the new one, not merging; old account/session.inc is obsolete.
3. Run Server\database\upgrade_existing.sql in phpMyAdmin. It adds/ensures the two rate-limit tables only. It does not delete accounts or characters.
   DO NOT import aiworld.sql into your live database; that file is an empty schema for a new installation.
4. Start XAMPP MySQL. Open Server\gamemodes\aiworld.pwn in Qawno, save and press F5. The archive does not contain a stale AMX.
5. Start omp-server.exe, connect using your existing launcher username and test.

PLAYER FLOW
- The original launcher nickname is captured once per connection. No username entry or switch-account button exists in game. New names cannot overlap across account and character namespaces; old rows remain untouched.
- Use the launcher to choose a different account; reconnect and authenticate normally.
- Each account may own three characters. Use /characters (or /switchchar) to save the current character and return to selection without reauthentication. The previous character has a Resume button.
- Switching requires alive/on foot, 15-second switch cooldown and 30 seconds without damage dealt/taken. Cancel leaves gameplay unchanged.
- Existing character progress and the 99-skin starter catalog are retained. No player/account inactivity deletion.

AUTH LIMITS (gamemodes/aiworld/account/security.inc)
- Registration: 2 bcrypt submissions per IP per rolling 24h, 20 server-wide per rolling hour.
- Login: 5 valid-length submissions per account and 15 per IP per rolling 5 min, 60 server-wide per minute.
- Counts include successful attempts; 3 incorrect verified passwords per connection ends that connection.
- Account lookup: 12 per IP and 60 server-wide per fixed minute, before any lookup SQL. These counters reset on restart.
- 1-second submission gate per connection, 120-second authentication deadline (shared timer; up to 5 seconds of timer granularity), max 4 outstanding bcrypt jobs and 2 worker threads. Database errors fail closed. Rate-limit records are purged every 5 minutes.
- Limits can affect shared connections (including localhost). No permanent IP identity lock. The global limits can cause temporary service denial under distributed abuse; this is not a network-level DDoS defense.
- Uses the existing synchronous MariaDB approach and a single server process. Public deployment needs least-privilege DB credentials, threaded SQL, network flood protection and gameplay anti-cheat. Character money authority and combat logging need further hardening before public release.

TEST: existing login, new registration, invalid passwords and reconnect throttling, 3 slots, skin paging, /characters confirm/cancel, save/restore and Resume, account stays same, no Switch Account entry, disconnect and login with different launcher nickname, account already active, switch while in vehicle/after combat, restart and verify rate limits.

Windows compiler and game runtime testing are required. The native APIs were checked against bundled includes; not compiled here.
