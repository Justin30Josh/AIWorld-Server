AIWORLD ROLEPLAY - LOCAL DEVELOPMENT
===================================
Current stable gameplay tag: v0.1.0. The Modern PH Urban UI patch is pending local approval.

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

PH ROLEPLAY COMPACT HUB - UI REVISION 3 (base 5f75894)
This patch updates the installed PH Character Hub revision 2. It contains only
three full replacement Pawn files and three updated documentation files.
Revision 2 must already be installed (as in the owner's latest screenshots).
1. Stop omp-server.exe. Preserve any unrelated local changes; keep the existing Git repo.
2. Extract the patch into C:\AIWorld\server\Server, preserving paths. Replace files.
   Do NOT delete Server, .git, settings.inc, config.json or the live database.
3. No SQL imports, extra plugins, client mods or texture packs required.
4. Compile gamemodes\aiworld.pwn in Qawno (F5); start the server.
5. Sign in. Click character rows: they must only change the selected preview.
   Click Enter world to spawn, or Resume when returning to the last played character.
   Select an empty row, then Create character. Confirm identity and skin; Back from
   review returns to the skin page. Creating focuses the new character in the hub.
6. Verify first/last skin pages for both genders, three slots, saved cash/skin/position,
   /characters, same account identity, cooldown and save checks. Check long names,
   click targets and preview at 800x600, 1366x768 and 1920x1080 if available.
   Test ultrawide separately. Avoid unnecessary test registrations.
   Click Simple mode for native lists without previews; select a slot and confirm.
   Use Visual to return. The simple skin picker uses Style IDs, page navigation
   and a Visual previews entry. /simpleui toggles the preference while playing,
   or enables it from a visual selector if chat is accessible. Session-only setting.
   Test both modes, including confirmation, Back, invalid selection, full slots,
   last page of each skin list, and saved progress after switching.
   Mobile compatibility requires testing on the actual compatible client; not
   guaranteed by native dialogs alone.
7. F1 SA-MP Keys is a native client overlay; close with OK. F7 toggles chat.
   No literal flag texture or actual world-camera scene is included. The right-hand
   character preview uses the stock client model-preview TextDraw.
8. Only after testing: AIWorld_Tools.bat > 1, confirm and enter description
   "Improve PH hub safe area and add simple UI mode". It commits and exports your source ZIP.
   If a test fails, do not commit; send compiler output/screenshots and affected files.
   Keep v0.1.0 stable tag unchanged until a new version is verified.

UI REVISION 3.1 - MENU GUIDANCE
Apply after compact UI revision 3: stop server, extract into Server, compile and test.
While playing, type /simpleui to toggle between native lists and visual previews.
Then /characters opens the chosen menu (normal switching restrictions apply).
Type /simpleui again to return to visual menus. In the simple character list,
click Visual to return to previews. In the simple skin list, choose Visual previews.
The setting lasts for the current connection. The permanent OK hint was removed;
if the client itself opens SA-MP Keys, close that separate help window with OK.
No database changes. After testing, use AIWorld_Tools.bat option 1 to save.

Recovery: Git tracks code, not database data. Preserve private local settings and live
DB backups outside the source repository. Do not blindly reset or overwrite unrelated work.
