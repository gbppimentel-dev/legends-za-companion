# Compatibility

| Component | Recorded configuration |
| --- | --- |
| Device | AYN Thor Max, Android 13 |
| Host | Peanuts Native 0.1.10 |
| Game | Pokémon Legends: Z-A 2.0.2 with complete DLC installed |
| Title | `0100F43008C44000` |
| Executable build | `B1F12FD919EAE86AB8A978317677E64BCE443D1F000000000000000000000000` |
| Delivery | Android ARM64 dual-screen mod; module ABI 1; minimum runtime 25 |
| Layouts | 1240×1080 and alternate 1240×1240 canvases |

The executable build gate is intentional: native addresses and the game-thread helper are pinned to this build. Another update, emulator, architecture or device has not been certified by this release. Compatibility inherited from upstream is not additional hardware test evidence.

## Limits

- Device validation used an early-game save. Late-game Mega controls, every mission branch and every form or DLC encounter were not individually exercised.
- The living-dex policy contains 452 entries under the fork's collection policy. This is a UI/ownership catalogue, not a guarantee that every entry is naturally obtainable offline. The repository does not distribute save edits, event unlocks or collection additions.
- “Owned Now” depends on available live party/box observations and save fallbacks; historical caught status is a separate concept. Keep an in-game save current when relying on fallback data.
- Missions use game-stage mappings. Unknown mappings do not receive a guessed highlight. The confirmed regression is main mission 005, work 60 → purpose 40.
- Back history is in memory and resets with the module. It is not an Android-wide Back replacement.
- Explicit game actions retain upstream availability and state checks. Exercise particular care with inventory or team changes and keep a private save backup.
- A 60 FPS target, generated frames, temperatures and main-screen post-processing are host/device settings. This companion does not configure them or promise a performance level.

See [validation](VALIDATION.md) for what was actually checked.
