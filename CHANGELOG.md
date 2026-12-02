# AIWorld changelog

## Unreleased - Flat UI and administration foundation
- Replaced five-strip simulated rounding with single native flat rectangles, muted primary blue and existing gold selected indicator; full hit area. Preserves Visual/Simple mode, skin catalog and layout.
- Added account-level staff rank, duty, native /admin menu, online accounts, staff list, persistent account bans, warnings/kicks/unbans, audit history and rate-limited player reports. Staff actions enforce rank and duty; bans checked after correct-password authentication.
- Required additive migration `database/migrations/001_administration.sql`; full empty schema updated to six tables. No existing player deletion or automatic staff promotion. ROADMAP.md tracked and permitted by Git export guard; guard also rejects common dumps of ban/audit records.
- Teleport/spectate/freeze and advanced admin UI/ticket workflow deferred until player-state safety is designed. No mods, new plugins, or economy changes. Local compile, MariaDB and gameplay tests pending.

## Unreleased - Modern PH Urban UI foundation (revision 4)
- Based on owner-committed a53e1b9. Split native UI styling and drawing/lifecycle into theme.inc and components.inc; selector.inc keeps menu-specific behavior. Added lightweight five-strip rounded-look buttons and rows, reduced overall body width, adjusted type proportions and model zoom, and standardized the five-step character creation labels.
- Shared passive native-dialog backdrop, simple mode and concise menu guidance retained; no custom texture, client mod, fake flag or dependency. No new gameplay, SQL, security-rule, account or persistence changes. Existing 99 skin whitelist retained. Local compile and device/interaction tests required before committing.

## Unreleased - UI revision 3.1 (menu guidance)
- Removed the permanent OK/client-help hint; kept a clear chat hint on native input screens. Added simple-mode explanations to the character hub and skin picker, a /simpleui guide on spawn and clearer toggle feedback. Simple list titles identify the mode. No logic, security, database, dependency or layout redesign.

## Unreleased - PH Roleplay compact hub (UI revision 3)
- Reduced hub and skin menu footprint, reserved generous bottom margin, changed model previews from wide stretched rectangles to portrait-proportioned rectangles and reduced vertical font scaling. Login and creation backdrop footers moved into the safe area.
- Added optional session-only Simple mode using native character and skin lists with confirmation, with return to visual mode and `/simpleui` command. No model previews or branded backdrop in simple mode. Both modes reuse existing server-side account/ownership/slot/skin checks.
- No schema, authentication, save, spawn, cooldown, skin whitelist or dependency changes. Actual physical proportions and client compatibility still require testing; no automatic resolution detection or mobile support guarantee.

## Unreleased - PH Roleplay character hub (UI revision 2)
- Replaces three repeated character cards with three compact selectable rows, one large native model preview and one explicit Enter world/Resume/Create action. Highlighting a slot never spawns a player or writes data. The last played character is preselected when switching; a newly created character is preselected on return.
- Character list is loaded once per hub entry and cached for slot browsing; ownership and slot limit remain checked by existing server-side database logic. No schema, authentication limits, save, spawn or character-switch cooldown changes.
- Removed the approximate flag mark; retained the navy/blue/gold palette and separate AIWORLD / PH ROLEPLAY wordmark. Native input dialogs have a passive, compact branded backdrop; skin picker retains 99 skins and four previews per page. Review step before creation remains.
- No new client mods, textures, external assets or plugins. Large model preview is a native TextDraw, not a cinematic world camera or custom browser UI. F1 help/chat are client-owned. Local Windows compilation and real layout/hitbox/regression tests pending.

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
