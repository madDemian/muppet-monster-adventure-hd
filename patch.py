#!/usr/bin/env python3
"""patch.py FOLDER : adds the picture effects, the mouse and F6 to the Muppet Monster Adventure port v0.1 in FOLDER.
Works on any system. On Windows Muppet-Patch.exe does the same without Python."""
import hashlib, pathlib, shutil, sys
HERE = pathlib.Path(__file__).resolve().parent
PORT = '818bbf69a6c1e2494a3a9ba3c370e1b801a08eb0c40e243d3866c04c5794694c'
SDL = 'b67bca20a0a35c0e0689495f9f3095526aa6575543c2678646c1593107410800'


def sha(p):
    return hashlib.sha256(p.read_bytes()).hexdigest()


def changes(d):
    """The final-image shader and the names of its two menu entries: [(offset, new bytes)]; every text keeps its room."""
    out = []

    def swap(at, new):
        room = d.index(0, at) - at
        assert len(new) <= room, (len(new), room)
        out.append((at, new + b'\0' * (room - len(new))))
    key = b'#version 330 core\nin vec2 uv; uniform sampler2D u_src; uniform vec2 u_scale'
    assert d.count(key) == 1
    swap(d.index(key), (HERE / 'shader/final.glsl').read_bytes().strip())
    k = d.index(b'\0Scanlines\0CRT\0')
    swap(k + 1, b'Enhanced')
    swap(k + 11, b'Max')
    return out


def patched(d):
    d = bytearray(d)
    for at, new in changes(d):
        d[at:at + len(new)] = new
    return bytes(d)


def main(folder):
    exe, dll, real = folder / 'muppetmonster.exe', folder / 'SDL2.dll', folder / 'SDL2real.dll'
    if not exe.is_file() or not dll.is_file():
        sys.exit(f'The port (muppetmonster.exe and SDL2.dll) is not in {folder}')
    before = folder / 'muppetmonster-original.exe'
    if sha(exe) == PORT:
        new = patched(exe.read_bytes())
    elif before.is_file() and sha(before) == PORT:
        new = patched(before.read_bytes())
    else:
        sys.exit('This is not version 0.1 of the port. Nothing was changed.')
    if not (real.is_file() and sha(real) == SDL) and sha(dll) != SDL:
        sys.exit('SDL2.dll is not the one of version 0.1 of the port. Nothing was changed.')
    if sha(exe) == PORT:
        shutil.copy2(exe, before)
    if sha(dll) == SDL:
        shutil.copy2(dll, real)
    exe.write_bytes(new)
    shutil.copyfile(HERE / 'bin/SDL2.dll', dll)
    if not (folder / 'mouse.ini').exists():  # the first time: the keys that go with the mouse
        ini = folder / 'muppetmonster.ini'
        if ini.exists():
            shutil.copy2(ini, folder / 'muppetmonster-before.ini')
        shutil.copyfile(HERE / 'bin/muppetmonster.ini', ini)
        shutil.copyfile(HERE / 'bin/mouse.ini', folder / 'mouse.ini')
    print('patched:', folder)


if __name__ == '__main__':
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    main(pathlib.Path(sys.argv[1]).expanduser().resolve())
