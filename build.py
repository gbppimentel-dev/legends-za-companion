#!/usr/bin/env python3
"""Build the source-only module, run host tests, or package an Android companion."""
import argparse, hashlib, json, os, platform, shutil, subprocess, sys, zipfile
from pathlib import Path
ROOT = Path(__file__).resolve().parent
SRC = ROOT / 'src'
BUILD = ROOT / 'build'
DIST = ROOT / 'dist'
TITLE = '0100F43008C44000'
OOZ = ROOT / 'vendor/third_party/ooz'
BC = ROOT / 'vendor/bc_decoder'
INCLUDES = [SRC, ROOT / 'vendor', ROOT / 'vendor/eden', BC]
SUPPORT = [SRC / n for n in ('za_live.cpp', 'za_save.cpp', 'za_assets.cpp', 'za_font.cpp')]
SUPPORT += [OOZ / (n + '.cpp') for n in ('kraken', 'lzna', 'bitknit', 'oozlib')]
SUPPORT += [BC / 'bc_decoder.cpp']


def run(args):
    subprocess.run([str(a) for a in args], check=True, cwd=ROOT)


def flags():
    return ['-std=c++20', '-O2', '-ffile-prefix-map=' + str(ROOT) + '=.',
            *['-I' + str(p) for p in INCLUDES]]


def host_tests():
    compiler = os.environ.get('CXX', 'clang++')
    if not shutil.which(compiler):
        raise SystemExit('Install a C++20 compiler, or set CXX.')
    BUILD.mkdir(exist_ok=True)
    run([sys.executable, ROOT / 'tests/layout.py'])
    run([sys.executable, ROOT / 'tests/publication.py'])
    for name, sources in (
        ('navigation', [ROOT / 'tests/navigation.cpp', *SUPPORT]),
        ('living_dex', [ROOT / 'tests/living_dex.cpp', SRC / 'za_save.cpp']),
    ):
        output = BUILD / (name + ('.exe' if os.name == 'nt' else ''))
        run([compiler, *flags(), *sources, '-o', output])
        run([output])


def ndk_bin(explicit):
    candidates = [explicit, os.environ.get('ANDROID_NDK_HOME'), os.environ.get('ANDROID_NDK_ROOT')]
    sdk = os.environ.get('ANDROID_SDK_ROOT') or os.environ.get('ANDROID_HOME')
    if sdk:
        candidates += sorted((Path(sdk) / 'ndk').glob('*'), reverse=True)
    host = {'Darwin': 'darwin-x86_64', 'Linux': 'linux-x86_64', 'Windows': 'windows-x86_64'}[platform.system()]
    for candidate in candidates:
        if not candidate:
            continue
        directory = Path(candidate) / 'toolchains/llvm/prebuilt' / host / 'bin'
        if directory.is_dir():
            return directory
    raise SystemExit('Set ANDROID_NDK_HOME or pass --ndk /path/to/android-ndk-r28c.')


def android_build(ndk):
    directory = ndk_bin(ndk)
    suffix = '.cmd' if os.name == 'nt' else ''
    compiler = directory / ('aarch64-linux-android33-clang++' + suffix)
    BUILD.mkdir(exist_ok=True)
    DIST.mkdir(exist_ok=True)
    module = BUILD / (TITLE + '.so')
    run([compiler, *flags(), '-shared', '-fPIC', '-fvisibility=hidden',
         '-fvisibility-inlines-hidden', '-static-libstdc++', '-Wl,-z,max-page-size=16384',
         '-Wl,--no-undefined', '-Wl,--version-script=' + str(SRC / 'exports.map'),
         SRC / (TITLE + '.cpp'), *SUPPORT, '-o', module])
    run([directory / ('llvm-strip.exe' if os.name == 'nt' else 'llvm-strip'), '--strip-unneeded', module])
    files = {p.relative_to(ROOT / 'package').as_posix(): p.read_bytes()
             for p in (ROOT / 'package').rglob('*') if p.is_file()}
    module_path = f'dualscreen/modules/android-arm64-v8a/{TITLE}.so'
    files[module_path] = module.read_bytes()
    if b'/Users/' in files[module_path] or str(ROOT).encode() in files[module_path]:
        raise SystemExit('Build contains an unnormalized local source path.')
    digest = hashlib.sha256(files[module_path]).hexdigest()
    for name in ('package.json', 'dualscreen/manifest.json'):
        document = json.loads(files[name])
        document['module']['libraries']['android-arm64-v8a']['sha256'] = digest
        files[name] = (json.dumps(document, ensure_ascii=False, indent=1) + '\n').encode()
    version = json.loads(files['package.json'])['version']
    archive = DIST / f'{TITLE}-PokemonLegendsZA-{version}-android.dsmod.zip'
    with zipfile.ZipFile(archive, 'w', zipfile.ZIP_DEFLATED, compresslevel=9) as output:
        for name, data in sorted(files.items()):
            output.writestr(name, data)
    (DIST / 'SHA256SUMS').write_text(hashlib.sha256(archive.read_bytes()).hexdigest() + '  ' + archive.name + '\n')
    print(archive)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--test', action='store_true', help='Run host tests without Android SDK/NDK or game data.')
    parser.add_argument('--ndk', help='Android NDK installation directory; r28c is the reference toolchain.')
    args = parser.parse_args()
    if args.test:
        host_tests()
    else:
        android_build(args.ndk)
