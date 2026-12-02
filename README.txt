AIWORLD ROLEPLAY - LOCAL DEVELOPMENT
===================================
Current gameplay baseline: v0.1.0. This package adds project tooling and schema hygiene.

ONE-TIME INSTALLATION OF THIS PACKAGE
1. Stop omp-server.exe. Export the live aiworld database privately in phpMyAdmin.
2. Rename the existing C:\AIWorld\server\Server folder to Server_before_tools (choose an unused name).
3. Extract this ZIP to C:\AIWorld\server so the new Server folder contains omp-server.exe and .git.
   Do not merge old files or copy the old .git into the new folder. Keep the old folder as a backup.
4. No SQL import/migration is necessary if the four-table live database already exists.
5. Start XAMPP MySQL. Open gamemodes\aiworld.pwn in Qawno, save and press F5.
   The compiled .amx and generated .xml are intentionally omitted from this package.
6. Start omp-server.exe and test login, character creation, selection, /characters and persistence.
7. Double-click AIWorld_Tools.bat. Choose 3 (status), then 2 (export). Git is already initialized.
   Existing history and v0.1.0 tag are retained. No GitHub, remote, or account is needed.

DAILY WORKFLOW (NO GIT COMMANDS NEEDED)
- For a new feature, share AIWorld_Source.zip from the parent folder when the assistant needs source.
- Extract only the patch files into Server, preserving their relative paths. Do not replace .git.
- If supplied, review and run only the new SQL migration after a private database backup.
- Compile using Qawno F5, test the feature and previous working features.
- Double-click AIWorld_Tools.bat, choose 1, type YES, and enter a short description.
  This stages allowed files, commits the tested changes and exports the updated source ZIP.
- Choose 2 or double-click Export_Source.bat to export without changing Git history.
  Export refuses a dirty worktree; it never silently exports an older version as if current.
  If export fails, the previous ZIP may still exist. Do not upload it as the latest source.
- Choose 3 to see status, 4 to view history and tags, 5 to exit.
- The helpers do not compile, start the server, edit the live database, push to GitHub, or undo changes.
  They check for common live player dumps/hashes but are not a complete secret scanner.
- Update PROJECT_CONTEXT.md and CHANGELOG.md with each feature (normally included in patch).

DATABASE FILES
- database/aiworld.sql = EMPTY, complete schema for a new installation ONLY.
- database/upgrade_existing.sql = historical idempotent migration for missing rate-limit tables.
- Future numbered SQL migrations go in database/migrations/; keep the full empty schema current.
- Live phpMyAdmin data exports belong outside Server and outside any source ZIP.
- Never overwrite aiworld.sql with a live export. Git does not back up player data or ignored settings.
- Do not run either SQL file merely because you install this tooling update.

PRIVATE LOCAL FILES
- gamemodes/aiworld/core/settings.inc and config.json are retained for your existing local setup.
- settings.example.inc is a safe template, not used at runtime. Keep the real settings.inc private.
- Source export excludes settings.inc, config.json, .git, plugins, DLLs, executable files, logs and AMX.
- Full server archive is private; do not distribute it as a source-sharing archive.

NEXT PHASE: UI POLISH
Current UI is deliberately unchanged. Fix chat overlap, font/layout consistency and PH-inspired
visual direction next. F1 SA-MP Keys is a client overlay (close it with OK); F7 toggles client chat.
Keep password entry native and masked unless a compatible secure input alternative is available.
No new economy, jobs, inventory or vehicle features until the menu is accepted and regression-tested.

Recovery: keep Server_before_tools and private DB export until the new copy works. For code rollback,
use Git history with guidance rather than deleting files or blindly resetting. Git cannot roll back DB data.
