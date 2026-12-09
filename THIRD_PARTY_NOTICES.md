# Third-party notices

## Original companion and host interfaces

This project adapts the Pokémon Legends: Z-A module and package from [igawa6/eden-duo-companions](https://github.com/igawa6/eden-duo-companions), with the source snapshot pinned at `206bd6beae8880c0be339d6e0142b20f06a82175`. The local fork began with the 1.1.0 companion package. Existing source copyright/SPDX notices, declarative load-plan/helper data and build gates are retained. Covered companion code is GPL-3.0-or-later; see [LICENSE](LICENSE).

The ABI/extension/SDK headers in `vendor/eden/` retain their Eden DSMod GPL notices. They are the minimal header snapshot used by the local fork, exported from the existing Wild Companion build dependencies. Peanuts Native and Eden Duo are separate hosts; no host APK is bundled. Source file hashes are recorded in [vendor provenance](vendor/PROVENANCE.json).

## ooz

`vendor/third_party/ooz/` is the companion repository's portable ooz source, based on [powzix/ooz](https://github.com/powzix/ooz), commit `05038060aa68f9187ae9923b2388ca8db40e58d1`, with portable scalar SIMD and library wrappers. It is GPL-3.0-or-later. Its original `COPYING`, source headers and README are included. That README also discusses other upstream title modules; those descriptions are not Z-A validation claims.

## stb_truetype

`vendor/third_party/stb_truetype.h` retains Sean Barrett and contributors’ dual MIT/public-domain terms in the header. The game-font decoder uses it for font rasterization; no game font file is redistributed.

## BC texture decoder

`vendor/bc_decoder/` retains its **MPL-2.0** notices for the Skyline Team and contributors and the SwiftShader authors. The source identifies its derivative origin as [SwiftShader BC_Decoder.cpp](https://github.com/google/swiftshader/blob/d070309f7d154d6764cbd514b1a5c8bfcef61d06/src/Device/BC_Decoder.cpp). Full MPL-2.0 and Apache-2.0 texts accompany these files; original header attribution is retained. The local files were exported from Peanuts Native's `dm/peanuts/third_party/bc_decoder/`; its project-level MIT notice is retained separately and does not replace the decoder's own license.

## Game resources and screenshots

Pokémon Legends: Z-A, Pokémon names and characters, game text, artwork, fonts and related marks belong to Nintendo, The Pokémon Company, Game Freak and other respective rights holders. They are not relicensed under GPL or claimed as original project content. The screenshot documents the unofficial companion in use. Live names, images, maps and fonts are read from the user's game installation; no game executable/package, keys, firmware, save or complete extracted-resource cache is distributed.

The package includes interface shape assets and a local flat CRT texture retained from the companion fork. SDK/NDK tooling is obtained separately. No signing secret or Lossless Scaling DLL is included.
