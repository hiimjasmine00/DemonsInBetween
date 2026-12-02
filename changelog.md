# Demons In Between Changelog
## v1.7.6 (2026-12-02)
- Added legendary and mythic textures for the new demon difficulties
- Added GDPS checks to prevent use of the mod outside of the main servers
- Added an option to disable the new demon difficulties in the settings ([#21](https://github.com/hiimjasmine00/DemonsInBetween/issues/21))
- Added an option to disable notifications for when the GDDL is loaded in the settings ([#17](https://github.com/hiimjasmine00/DemonsInBetween/issues/17))
- Fixed quick search not working when used before the GDDL is loaded ([#22](https://github.com/hiimjasmine00/DemonsInBetween/issues/22))

## v1.7.5 (2026-11-27)
- Fixed a bug where exiting quick search would sometimes crash the game on Android and macOS ([#25](https://github.com/hiimjasmine00/DemonsInBetween/issues/25))

## v1.7.4 (2026-11-27)
- Ported to Geometry Dash v2.209 / Geode SDK v6.0.0

## v1.7.3 (2026-10-15)
- Fixed a bug where the mod would fail to load on Android devices

## v1.7.2 (2026-10-15)
- I have the work ethic of a snail, and even that might be generous.
- Changed the Infinite Demon from Society to GRIEF

## v1.7.1 (2026-08-09)
- Fixed a bug where GDDP Override and Grandpa Demon Override would override difficulties before checking if the level was on the GDDL (Reported by [fardcoin](user:16858187))
- Tweaked internal behavior of Quick Search
- Updated gallery images to use the new difficulty sprites

## v1.7.0 (2026-08-08)
- **The Mega Update**
- Added 10 new demon difficulties past Extreme Demon
- Added "Grandpa Demon Override" setting to override Grandpa Demon difficulties with the new difficulties

## v1.6.0 (2026-07-18)
- Added an event-based API for other mods to use, allowing them to get the GDDL data without having to fetch and parse it themselves

## v1.5.7 (2026-06-21)
- Added notifications for when the GDDL data is successfully loaded or fails to load

## v1.5.6 (2026-06-16)
- Add compatibility with unofficial ports of "Grandpa Demon" by ItzKiba

## v1.5.5 (2026-02-27)
- Fixed setting change events

## v1.5.4 (2026-02-15)
- I don't want to talk about it

## v1.5.3 (2026-02-14)
- Ported to Geometry Dash v2.208 / Geode SDK v5.0.0
- Added support for the new GDDL expansion tiers (Tiers 36-39)

## v1.5.2 (2025-10-27)
- Fixed a bug where the demon breakdown would not count main levels (Reported by [BoiledGold](user:33943442))

## v1.5.1 (2025-10-21)
- Fixed a bug where the demon breakdown upload would fail

## v1.5.0 (2025-08-28)
- Added the ability to upload demon breakdowns via the "User Data API" mod

## v1.4.12 (2025-06-22)
- Ported to Geode v4.6.1

## v1.4.11 (2025-04-14)
- Refined iOS support

## v1.4.10 (2025-04-06)
- Added support for iOS

## v1.4.9 (2025-04-01)
- Internal code changes (April Fools' Day)

## v1.4.8 (2025-02-11)
- Added a setting to enable or disable the demon breakdown
- Fixed a bug where the demon breakdown's numbers would be shifted

## v1.4.7 (2025-02-07)
- Switched back to the spreadsheet, fixing a few bugs and removing the refresh button
- Added node IDs to the quick search popup and demon breakdown
- Redesigned the mod logo
- Updated the gallery to include the demon breakdown

## v1.4.6 (2025-01-07)
- Added back demon refresh button in the level info page
- Fixed enjoyment rating not showing up in the demon info popup

## v1.4.5 (2024-11-24)
- Fixed some crashes related to exiting menus too quickly
- Fixed difficulties disappearing on failed requests

## v1.4.4 (2024-11-24)
- Fixed constant reloading of the demon difficulties

## v1.4.3 (2024-11-24)
- Altered dynamic loading as to not break compatibility with other mods

## v1.4.2 (2024-11-22)
- Fixed level browsers not working

## v1.4.1 (2024-11-22)
- Fixed the demon info button in the level info page not working

## v1.4.0 (2024-11-22)
- Added detailed demon breakdown to the main menu profile page
- Switched to dynamic loading for the demon difficulties
- Fixed BetterInfo buttons in the quick search menu

## v1.3.1 (2024-11-18)
- Fixed an incompatibility with the mod "Overcharged Main Levels" by Firee

## v1.3.0 (2024-11-15)
- Ported to Geode v4.0.0-beta.1

## v1.3.0-beta.1 (2024-11-13)
- Added auto-refreshing for the demon difficulties in the level info page
- Ported to Geometry Dash v2.207

## v1.2.5 (2024-10-12)
- Attempted to fix that Android crash again

## v1.2.4 (2024-09-04)
- (Possibly) Fixed a bug where the game would sometimes crash when clicking on the demon info button on Android
- Fixed a bug where the demon difficulty would show if the main level was locked
- Fixed some GDPS conflicts with main level ratings

## v1.2.3 (2024-08-27)
- Added mythic textures, for when a level is rated mythic
- Removed the GodlikeFaces requirement for the legendary and mythic textures, replacing it with settings
- Added a setting to enable or disable the additional demon difficulties

## v1.2.2 (2024-08-26)
- Fixed legendary demons being offset by slight amounts

## v1.2.1 (2024-08-23)
- Fixed a bug where demons would be offset by one tier due to flooring instead of rounding

## v1.2.0 (2024-08-22)
- Added main level support for the new demon difficulties
- Added decimal support for the demon info button in the level info page
- Added GDDP Integration override setting
- Moved the demon info button in the level info page to the left side of the page
- Tweaked the quick search popup

## v1.1.7 (2024-07-19)
- Fixed a bug where the demon's original difficulty would be displayed as "Extreme Demon" in the demon info popup

## v1.1.6 (2024-07-18)
- Reduced cache refresh time from 7 days to 2 days
- Moved the cache refresh button to a new demon info button in the level info page

## v1.1.5 (2024-07-18)
- Added cache refreshing for a level's demon difficulty under the refresh button in the level info page

## v1.1.4 (2024-07-11)
- Added some compatibility with the mod "GodlikeFaces" by adyagmd

## v1.1.3 (2024-07-01)
- The last update actually didn't fix the main menu crash lmfaooooo
- Updated to use the GDDL spreadsheet, so that the mod doesn't crash the API like it did before
- Added caching for the GDDL spreadsheet, so that the mod doesn't have to download it every time it's opened

## v1.1.2 (2024-07-01)
- Fixed a main menu crash

## v1.1.1 (2024-06-27)
- Changed sorting of levels in the quick search

## v1.1.0 (2024-06-25)
- Added a quick search popup to the level search menu
- Added an image of the popup to the about page

## v1.0.7 (2024-06-20)
- Prepared for v1.1.0

## v1.0.6 (2024-06-16)
- Fixed a bug where the difficulties would not load if the main menu was exited too quickly

## v1.0.5 (2024-06-14)
- Finalized the release of v1.0.5

## v1.0.5-beta.1 (2024-06-08)
- Fixed a few things

## v1.0.4 (2024-06-07)
- Fixed the alignment of the "Bizarre Demon" difficulty sprite
- Ported to Geometry Dash v2.206

## v1.0.3 (2024-05-29)
- Fixed the alignment of the "Tricky Demon" difficulty sprite

## v1.0.2 (2024-05-26)
- Fixed incompatibility with the mod "GDDP Integration" by Minemaker0430

## v1.0.1 (2024-05-26)
- Fixed the alignment of the difficulty sprites

## v1.0.0 (2024-05-25)
- Initial release
