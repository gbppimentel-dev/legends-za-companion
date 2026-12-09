# Building

Requirements: Python 3.10+, a C++20 host compiler for tests, and Android NDK r28c (`28.2.13676358`) for the module. No Python packages, Gradle project, JDK, game installation or sibling repository is needed for local compilation.

```sh
python3 build.py --test
export ANDROID_NDK_HOME=/path/to/android-ndk-r28c
python3 build.py
```

Alternatively pass `--ndk /path/to/android-ndk-r28c`. `ANDROID_NDK_ROOT` and installed NDK directories under `ANDROID_SDK_ROOT` / `ANDROID_HOME` are also searched. Set `CXX` to choose the C++20 test compiler. macOS and Linux are the reference script paths; other hosts are not device-validated.

The Android compiler is `aarch64-linux-android33-clang++`. The module is linked with static libc++, hidden symbols, the checked-in export map and 16 KB maximum page alignment. Output goes to ignored `build/` and `dist/` directories. The package builder updates both module hashes and writes `dist/SHA256SUMS`.

## Source layout

- `src/` is the complete local title-module source used by this fork. Existing upstream source notices remain intact.
- `package/` is the editable final package skeleton, including the manifest and build-pinned load plan. It contains no native binary; `build.py` supplies that from source. UI shapes and the CRT texture are already rasterized, so Pillow is not a build dependency.
- `vendor/` contains the three host ABI/SDK headers and the small source dependencies required by the title module, with notices.
- `fork.json` pins provenance and release compatibility.

## Releases

The initial public release is a clean CI build of the exported nav.5 source, with source-path normalization so assertion messages do not embed the development machine’s home directory. The historical local archive is kept privately. Rebuilding on another machine/compiler can change the module build ID, binary and archive hashes. The clean build is not a claim of fresh hardware testing; see the recorded validation.

Do not put saves, ROMs, decrypted resource caches, private keys or device-control scripts in this repository. The CI workflow has read-only repository permissions and no signing secret.
