AIWORLD ROLEPLAY - LOCAL DEVELOPMENT
===================================
Current stable gameplay tag: v0.1.0. Flat UI revision 5 and administration are pending local approval.

INSTALLATION NOTES
- This update is a source-only patch for your existing Server folder, not a full server.
- Keep existing .git, private settings, config, plugins, compiler and executable.
- Follow the FLAT UI + ADMINISTRATION instructions below.
- A fresh full runtime installation requires open.mp, MySQL, samp-bcrypt and Qawno
  matching PROJECT_CONTEXT.md, private settings.inc, and the empty six-table schema.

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
- Do not import the full schema over a live database. For this update run only 001_administration.sql.

PRIVATE LOCAL FILES
- gamemodes/aiworld/core/settings.inc and config.json are retained for your existing local setup.
- settings.example.inc is a safe template, not used at runtime. Keep the real settings.inc private.
- Source export excludes settings.inc, config.json, .git, plugins, DLLs, executable files, logs and AMX.
- Full server archive is private; do not distribute it as a source-sharing archive.

FLAT UI + ADMINISTRATION FOUNDATION (source patch)
1. Stop omp-server.exe and back up the live aiworld database privately.
2. Extract this patch into C:\AIWorld\server\Server. Replace files; do not replace .git.
3. In phpMyAdmin select aiworld, open SQL, paste and execute database/migrations/001_administration.sql.
   Do not import aiworld.sql or delete your existing tables. No additional plugins or mods.
4. Open gamemodes\aiworld.pwn in Qawno and press F5. Start server after successful compile.
5. Assign owner with phpMyAdmin SQL (replace example with your actual launcher username):
   UPDATE accounts SET admin_level = 5 WHERE username = 'YOUR_LAUNCHER_NICKNAME';
   Check that exactly your own account is affected. The account must already exist. Reconnect.
6. Use /admin, then begin duty; /players shows stable account IDs (#), not player IDs.
   /admins lists active staff. /report <message> works for normal players.
   /warn <account ID> <reason> and /kick <account ID> <reason> require Moderator+ on duty.
   /ban <account ID> <reason>, /unban <account ID> <reason>, /adminlogs require Administrator+ on duty.
   /reports and /players require Helper+ on duty. Do not test bans on your only owner account.
   Reasons 3-100 plain ASCII characters. Commands rate-limited. Reports: one/account/min, 20/server/min.
7. Test UI, both menu modes, character switching, authentication limits, admin permissions and audit logs.
   For full sanctions testing use a separate non-admin test account and, if possible, another client.
   You can ban/unban that account while offline. Reconnect as the test account to confirm enforcement.
   Do not disable the existing registration/login limits to test. Localhost shares one IP limit.
   Duty clears on death or successful character switch. No teleport/godmode/spectate/freeze commands yet.
8. After tests pass, use AIWorld_Tools.bat > 1, YES, and enter:
   Finalize flat UI and add administration foundation
   This saves the source, ROADMAP and migration, then exports the updated source ZIP.

Recovery: Git tracks code, not live database data. Keep private DB and local settings backups.
The added tables are additive and can be left intact if code is rolled back to the old revision.
Do not reset existing history or delete unrelated work. See ROADMAP.md for feature sequence.
