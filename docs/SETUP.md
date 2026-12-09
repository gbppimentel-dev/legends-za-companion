# Setup

The reference configuration is AYN Thor, Android 13, Peanuts Native 0.1.10 and Pokémon Legends: Z-A 2.0.2, title `0100F43008C44000`. The recorded installation had the complete DLC. The public package does not supply or install the game or DLC.

## Installation and updates

1. Save in the game's own menu. Close the game through Peanuts Native.
2. Keep a private backup of your save and previous companion package.
3. Download the `.dsmod.zip` and `SHA256SUMS` from this repository's Releases. Do not unzip the package.
4. Optionally verify it with `shasum -a 256 -c SHA256SUMS` (macOS) or `sha256sum -c SHA256SUMS` (Linux).
5. Open Peanuts Native's game Companion section or Settings → Screens → Dual-screen companions → Install from file. Select the archive.
6. Wait for the successful installation message before launching the game. Launching while the import is pending can cause the update to be rejected as “close the game first.”
7. Start the game. On Thor, gameplay uses the upper display and the companion uses the lower display.

The package identity remains `PokemonLegendsZA`, so an in-place import updates the existing companion. It does not require a separate Android launcher shortcut or APK. Keep the established Peanuts game shortcut.

## Use

Eight tabs are always available: Team, Pokédex, Boxes, Map, Bag, Missions, Progress and Notebook. Use Back on detail screens to return along the path you opened. Team's Send In state follows the deployed actor and uses the original DDown recall input. Unknown live data can fall back to the saved snapshot; “Owned Now” should be assessed with the displayed ownership-source status.

Mission highlighting reads the live quest work when available and the save otherwise, then resolves the displayed hint through the game's stage configuration. Unknown mappings stay unhighlighted.

The companion's CRT effect is independent of the main game's shader. This package does not configure the main-screen CRT, performance overlays, frame generation or frame rate.

## Rollback

Save and close the game, then import your previous compatible companion package. Restart only after import completes. Backups and saves belong in private storage; do not attach them to a public issue.
