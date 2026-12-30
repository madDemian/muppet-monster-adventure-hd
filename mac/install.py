#!/usr/bin/env python3
"""Muppet Monster Adventure HD for Apple silicon Macs, from your own disc.

  python3 mac/install.py DISC [--to FOLDER]

DISC   the image of your own American disc (SLUS-01238): the .cue with its .bin files beside it, or a .chd;
       or assets.dat, if the port has imported the disc already
--to   where to install, "~/Games/Muppet Monster Adventure HD" if not given

It downloads the port v0.1 and the Wine engine from their own pages, checks them against a known SHA-256,
imports the disc and adds this project's patch. DISC is only read."""
import argparse, hashlib, os, pathlib, plistlib, re, shutil, subprocess, sys, zipfile
HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent))
sys.dont_write_bytecode = True
import patch
PORT = ('MuppetMonsterAdventure-v0.1-win64.zip', 'https://github.com/darkuni/muppet-monster-adventure-recomp/releases/download/v0.1/',
        'e8560736bf09019f8c3f089c18a7d961b2746e79b089ffb0bb521b0aeb408af6')
ENGINE = ('wine-v0.4.0-macos-arm64.tar.xz', 'https://github.com/athei/mach9/releases/download/v0.4.0/',
          '3b81aac9b93d5652872673b400769ec525f3bc2f1f7e2ec82c9f851d0a0db05d')


def sha_file(p):
    h = hashlib.sha256()
    with open(p, 'rb') as f:
        for b in iter(lambda: f.read(1 << 22), b''):
            h.update(b)
    return h.hexdigest()


def get(what, cache):
    name, url, want = what
    p = cache / name
    if p.exists() and sha_file(p) == want:
        return p
    p.unlink(missing_ok=True)
    print('Downloading', name, flush=True)
    subprocess.run(['curl', '-fL', '--progress-bar', '--retry', '5', '-o', str(p), url + name])
    if not p.exists() or sha_file(p) != want:
        sys.exit(f'{name} could not be downloaded. Check the connection and run this again.')
    return p


def disc_files(disc):
    """The .cue and the files that it names."""
    if disc.suffix.lower() != '.cue':
        return [disc]
    names = re.findall(r'FILE\s+"([^"]+)"', disc.read_text('utf8', 'replace'))
    out = [disc] + [disc.parent / n for n in names]
    for p in out:
        if not p.is_file() or p.parent != disc.parent:
            sys.exit(f'{p.name}, named in the .cue, is not beside it')
    return out


def main():
    a = argparse.ArgumentParser(usage=__doc__)
    a.add_argument('disc', type=lambda s: pathlib.Path(s).expanduser().resolve())
    a.add_argument('--to', type=lambda s: pathlib.Path(s).expanduser().resolve(), default=pathlib.Path.home() / 'Games/Muppet Monster Adventure HD')
    a.add_argument('--cache', type=lambda s: pathlib.Path(s).expanduser().resolve())
    o = a.parse_args()
    if sys.platform != 'darwin' or os.uname().machine != 'arm64':
        sys.exit('This installer is for Macs with Apple silicon (M1 and later).')
    if not o.disc.is_file() or o.disc.suffix.lower() not in ('.cue', '.chd', '.dat'):
        sys.exit('DISC must be a .cue, a .chd or assets.dat')
    if (o.to / 'installed').exists():
        sys.exit(f'There is a finished installation in {o.to}. Move it away first (your saves are in it).')
    if o.to.exists() and any(o.to.iterdir()) and not (o.to / 'unfinished').exists():
        sys.exit(f'{o.to} is not empty.')
    source = disc_files(o.disc)
    game, cache = o.to / 'game', o.cache or o.to / 'downloads'
    game.mkdir(parents=True, exist_ok=True)
    (o.to / 'unfinished').touch()
    cache.mkdir(parents=True, exist_ok=True)
    port, engine = get(PORT, cache), get(ENGINE, cache)
    with zipfile.ZipFile(port) as z:  # the checksum above says that it is the known file
        for i in z.infolist():
            if not i.is_dir():
                (game / pathlib.PurePosixPath(i.filename).name).write_bytes(z.read(i))
    print('Unpacking the Wine engine', flush=True)
    subprocess.run(['tar', '-xf', str(engine), '-C', str(o.to)], check=True)
    shutil.copy(HERE / 'run.sh', o.to)
    if o.disc.suffix.lower() == '.dat':
        shutil.copyfile(o.disc, game / 'assets.dat')
    else:
        print('Importing the disc', flush=True)
        temp = o.to / 'disc'  # a plain Latin path for the port
        temp.mkdir(exist_ok=True)
        for p in source:
            subprocess.run(['cp', '-c', str(p), str(temp / p.name)], stderr=subprocess.DEVNULL).returncode and shutil.copyfile(p, temp / p.name)
        log = o.to / 'import.log'
        with open(log, 'wb') as f:
            subprocess.run(['bash', str(o.to / 'run.sh'), 'muppetmonster.exe', '--import', 'Z:' + str(temp / o.disc.name).replace('/', '\\'), 'assets.dat'],
                           stdout=f, stderr=subprocess.STDOUT)
        if not (game / 'assets.dat').exists():
            sys.exit(f'The disc was not imported: see {log}')
        shutil.rmtree(temp)
    patch.main(game)
    ini = game / 'muppetmonster.ini'  # 6x and Max are too much for the graphics of a plain M3
    text = ini.read_text('utf8')
    for key, value in (('resolution_scale', 4), ('crt', 1)):
        text, n = re.subn(rf'(?m)^{key} = \d+', f'{key} = {value}', text)
        assert n == 1, key
    ini.write_text(text, 'utf8')
    app = o.to / 'Muppet Monster Adventure HD.app/Contents'
    (app / 'MacOS').mkdir(parents=True, exist_ok=True)
    (app / 'Resources').mkdir(exist_ok=True)
    shutil.copy(HERE / 'icon.icns', app / 'Resources')
    (app / 'Info.plist').write_bytes(plistlib.dumps(dict(CFBundleExecutable='run', CFBundleIconFile='icon', CFBundlePackageType='APPL',
        CFBundleIdentifier='local.muppet-monster-adventure-hd', CFBundleName='Muppet Monster Adventure HD', CFBundleShortVersionString='1.1')))
    (app / 'MacOS/run').write_text('#!/bin/bash\nexec bash "$(dirname "$0")/../../../run.sh"\n')
    (app / 'MacOS/run').chmod(0o755)
    (o.to / 'unfinished').rename(o.to / 'installed')
    if not o.cache:
        shutil.rmtree(cache)
    print(f'\nDone. Start "{o.to}/Muppet Monster Adventure HD.app".')


main()
