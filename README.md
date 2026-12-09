# Legends Z-A Companion

[![release](https://img.shields.io/github/v/release/gbppimentel-dev/legends-za-companion?include_prereleases)](https://github.com/gbppimentel-dev/legends-za-companion/releases)
[![checks](https://github.com/gbppimentel-dev/legends-za-companion/actions/workflows/ci.yml/badge.svg)](https://github.com/gbppimentel-dev/legends-za-companion/actions/workflows/ci.yml)
[![license: GPL-3.0-or-later](https://img.shields.io/badge/code-GPL--3.0--or--later-blue.svg)](LICENSE)

**A live second-screen companion for Pokémon Legends: Z-A on AYN Thor**, running through Peanuts Native. Keep the game above and use the lower screen for your team, living Pokédex, boxes, map, bag, missions, progress and notebook.

[download the preview](https://github.com/gbppimentel-dev/legends-za-companion/releases/tag/v1.1.4-nav.5) · [setup](docs/SETUP.md) · [compatibility](docs/COMPATIBILITY.md) · [report a bug](https://github.com/gbppimentel-dev/legends-za-companion/issues/new/choose)

**Current release:** 1.1.4-nav.5, an Android ARM64 `.dsmod.zip` companion package for **Z-A 2.0.2 + Peanuts Native 0.1.10**. It is installed inside Peanuts Native, rather than as a standalone APK. Validation is limited to one AYN Thor and an early-game save; see [the validation record](docs/VALIDATION.md).

## What It Does

- **Team:** centered single types and active status, spaced move details, a diamond move layout matching the game's controls, and a larger Send Out/In control with opposite arrows and corresponding colors.
- **Living Pokédex:** current ownership from party and boxes, separate historical caught status, and individual persistent-form entries with suffixes such as `No. 001 - A`. The collection policy includes major gender differences rather than every small visual difference.
- **Missions:** a mint highlight for the current objective, resolved through the game's quest-stage table. Stage counters and hint numbers are mapped separately; counter 60 in main mission 005 correctly selects “Complete three side missions,” rather than a later hint.
- **Navigation:** all eight primary tabs remain visible in two rows. Detail pages have explicit Back buttons with page history.
- **Map:** a proportional crop that fills the available area, marker controls and live position support.
- **Presentation:** a flat CRT texture for the lower screen, the existing game-font decoder, larger navigation labels and the refined spacing from the local Thor fork.
- **Existing companion tools:** box, bag, healing, move, progression and notebook features from the upstream companion remain available, subject to their build and game-state checks.

Ownership is observed rather than created: this package does not add Pokémon, items, event unlocks or completion flags. Some explicit gameplay controls use the upstream game-thread helper; the companion as a whole is not read-only. [Architecture](docs/ARCHITECTURE.md) · [privacy](docs/PRIVACY.md)

## Screenshot

Actual AYN Thor capture from December 4, 2026 while verifying the mission-stage fix in 1.1.4-nav.4. The current package adds a follow-scroll refinement; this image is not a fresh capture of nav.5. No invented future progress is shown.

<a href="docs/images/missions-device.png"><img src="docs/images/missions-device.png" width="620" alt="Legends Z-A companion on Thor, showing eight navigation tabs and the current Complete three side missions objective highlighted in mint"></a>

## Install

1. Prepare your own compatible **Pokémon Legends: Z-A 2.0.2** in Peanuts Native. Save and close the game before changing its companion.
2. Download the intact `.dsmod.zip` and `SHA256SUMS` from [Releases](https://github.com/gbppimentel-dev/legends-za-companion/releases/tag/v1.1.4-nav.5).
3. In Peanuts Native, use **Settings → Screens → Dual-screen companions → Install from file**, or the game's **Companion → Install from file** section.
4. Select the archive, wait for installation to finish, then start the game. The companion appears on the lower screen.

An imported package may be labelled **unverified** because it is outside the built-in catalog. [Setup and rollback](docs/SETUP.md) · [compatibility and limits](docs/COMPATIBILITY.md)

## Build & Test

```sh
python3 build.py --test
python3 build.py --ndk /path/to/android-ndk-r28c
```

Host tests need Python 3.10+ and a C++20 compiler. Android builds use NDK r28c, target Android API 33/ARM64 and support 16 KB page alignment. Set `ANDROID_NDK_HOME` instead of passing `--ndk` if preferred. No game dump, save, signing key, account or sibling checkout is needed to build or run host tests. [Build instructions](docs/BUILDING.md)

CI runs host checks and builds an Android package. The release is built from this source in CI with local source paths normalized. Device observations were recorded with the local nav.5 development line; the clean publication build has not been newly hardware-tested.

## Credits & License

Maintained by [gbppimentel-dev](https://github.com/gbppimentel-dev), adapted from [igawa6/eden-duo-companions](https://github.com/igawa6/eden-duo-companions). The upstream source snapshot is pinned in [fork.json](fork.json). Code covered by the companion retains **GPL-3.0-or-later**; vendored components retain their own notices, including MPL-2.0 for the BC decoder.

Pokémon names, characters, game art, text and fonts belong to their respective rights holders and are not relicensed here. Live resources are decoded from the player's own installation. No game package, keys, firmware, save, extracted game-resource cache or Lossless Scaling DLL is included. This is an unofficial fan project, unaffiliated with Nintendo, The Pokémon Company, Game Freak, AYN or the emulator authors. [Third-party notices](THIRD_PARTY_NOTICES.md)

## Repository Guide

| Path | Purpose |
| --- | --- |
| [src/](src/) | Native module and local fork changes |
| [package/](package/) | Editable manifest, load plan, UI shapes and CRT texture |
| [vendor/](vendor/) | Host ABI headers, ooz and BC decoder sources |
| [tests/](tests/) | Navigation, living-dex, layout and publication checks |
| [docs/](docs/) | Setup, architecture, compatibility and validation |
| [CHANGELOG.md](CHANGELOG.md) | Release history |

## AI-Assisted Development

I use AI agents and coding assistants to help build, debug, and document parts of this project. My workflow includes setting requirements, providing context and prompts, reviewing changes, and iterating on the results. Existing upstream and third-party credits still apply.
