# Validation

## Recorded device work — December 4, 2026

The companion was installed on AYN Thor through Peanuts Native 0.1.10. The current release package is `1.1.4-nav.5`.

- Navigation and Team appearance were inspected on the device during the nav.2–nav.4 iterations. The larger diamond-corner Send Out button, eight tabs and readable active-tab treatment were visible.
- The original numeric-suffix assumption for mission hints was wrong. The game's main-quest table was inspected read-only: mission 005 has internal work 60 while its displayed objective is purpose 40, “Complete three side missions, using the icons on your map as your guide.”
- nav.4 was visually checked highlighting that correct objective in mint, matching the game's native menu. `docs/images/missions-device.png` is the corresponding device capture. The initial follow target left part of the wrapped objective below the visible area.
- nav.5 changed the follow target to the last highlighted wrapped row. Its installation was confirmed successful after waiting for the game-stop acknowledgement. A fresh on-device visual check of that final scrolling refinement was not completed in the recorded session.
- No story objectives were completed for these UI checks. Reading the quest metadata and save fixture did not change the save.

The privately retained local nav.5 archive's SHA-256 is `ae61d29de713b1d5858315bea948e664375419a997b35d957417738e43911c19`; its module SHA-256 is `4df9078e2e40c18e5ec112dd7fda00a5589e94440ce15e9ab8f2cf68d46968c3`.

The public download is rebuilt from the same exported source in CI with normalized source paths. Its new hash is supplied in the release checksum; it is not the historical binary above, and was not newly tested on Thor. Static package assets and input mappings are retained.

## Publication checks

The public source export removes device scripts, personal paths, saves, game files and decoded resource caches. `python3 build.py --test` checks:

- Eight reachable, non-overlapping tabs and scroll regions on all 18 pages in both canvas sizes.
- Send controls do not cover move cards in either diamond or grid layouts.
- Nested Back history, root-tab resets and contextual fallback.
- Mission-stage selection, wrapped highlight rows and unknown/completed states.
- Living-dex identifiers, current ownership, exact forms/genders, egg exclusion, historical masks and transfer deduplication.
- Package version/title consistency, local UI asset references and publication boundaries.

These are host tests. They do not simulate every gameplay action, certify every live address or replace physical-device validation. CI separately compiles the ARM64 module and packages the companion.
