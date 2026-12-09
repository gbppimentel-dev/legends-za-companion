# Contributing

Run `python3 build.py --test` and build the Android package before submitting changes. Describe the affected game/host build and distinguish host checks from hardware observations. Keep the original font decoder, build gates and unknown-data handling unless the change explicitly addresses them.

Use synthetic fixtures or structural metadata in tests. Do not attach saves, game dumps, keys, firmware or decoded game-resource caches. Keep existing GPL and third-party notices. New game-address support needs its own evidence rather than removing the build gate.
