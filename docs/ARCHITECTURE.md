# Architecture

Peanuts loads `package/dualscreen/manifest.json`, its build-pinned load plan and the compiled ARM64 module. The manifest describes widgets, bindings, page transitions and input actions. The title module publishes observations and action state through the host ABI.

`za_live.*` reads supported live party, boxes, deployed actor, coordinates and quest work. `za_save.*` parses saved snapshots as a fallback. `za_living_dex.h` applies the persistent-form/gender policy and current-ownership matching. Neither parser writes save files.

`za_assets.*` resolves names, messages, icons, maps and progression metadata through the host's read-ROMFS interface. ooz decodes compressed members and the BC decoder handles texture blocks. `za_font.*` decodes the game's own font at runtime. Decoded game resources are not part of this source export.

The module's mission publisher joins quest work to the stage table, then the stage's purpose descriptor to the objective label. It must not equate an internal work counter with a label's numeric suffix. Unmapped values remain unhighlighted.

The native box, move, healing and related explicit tools retain upstream helper/mailbox and build/state gates. The checked-in load plan contains the upstream helper's declarative patch and guest-code data; it is not a game executable. Send Out/In uses the host's DUp/DDown command mapping and actual deployed-actor state.

Navigation is module-local history plus manifest page bindings. Primary tabs are permanent. The flat CRT texture is the final ordinary drawing layer; the game's upper-screen shader is independent.
