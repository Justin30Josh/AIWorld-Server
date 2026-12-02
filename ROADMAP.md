# AIWorld development roadmap

The goal is a Philippine-inspired roleplay server with realistic progression, no required client modifications, and consistent native UI. Complete and test each dependency before starting the next.

| Phase | Module | Status / completion criteria |
|---|---|---|
| 01 | Account and character foundation | Working baseline; preserve auth, throttles, three slots, in-game switching, persistence. |
| 02 | Native flat UI foundation | Local testing pending; theme/components, compact safe layout, Simple mode. |
| 03 | Administration foundation | Local testing pending; account ranks, staff duty, sanctions, audit, reports. |
| 04 | Core roleplay | Local IC/OOC chat, /me /do, player interactions, help, report workflow. Staff teleport/spectate/freeze with safe state isolation. |
| 05 | Economy | Server-authoritative cash, ledger, banking, controlled transfers, anti-duplication. |
| 06 | Inventory | Item definitions, per-character inventory, usage, capacity, drop/transfer validation. |
| 07 | Survival and gameplay HUD | Health, hunger/thirst after food/water access, injuries, death, notifications. |
| 08 | Jobs | Employment, validated work, payouts through ledger, delivery/taxi/trucking. |
| 09 | Vehicle ownership | Dealerships, persistent vehicles, keys, fuel, damage, garages, motorcycle customization. |
| 10 | Businesses and properties | Stores, housing, clothing shops, wardrobe. |
| 11 | Factions | Police, EMS, companies, organizations, faction skins and permissions. |
| 12 | Philippine world | Map, signage, locally inspired vehicles, transport and environment. |
| 13 | Public readiness | Threaded SQL, least privilege, security/load testing, network safeguards, backups, moderation operations. |

No placeholder features, mandatory graphics packs or unrelated rewrites. Update this roadmap when dependencies or priorities change. UI and staff foundation must pass regression tests before core roleplay begins.
