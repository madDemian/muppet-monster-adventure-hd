#!/bin/bash
# make.sh PORT_FOLDER : dist/Muppet-Patch.exe. PORT_FOLDER = the unpacked port v0.1. Needs makensis and python3.
# bin/SDL2.dll is built before it: mouse/build.sh PORT_FOLDER/SDL2.dll OUT_DIR (needs mingw-w64)
set -e; [ -n "$1" ] || { echo "usage: make.sh PORT_FOLDER"; exit 1; }
port="$(cd "$1" && pwd)"; cd "$(dirname "$0")"; mkdir -p ../dist; W=$(mktemp -d); trap 'rm -rf "${W:?}"' EXIT
python3 - "$port" "$W" <<'P'
import sys,hashlib,pathlib
sys.path.insert(0,'..');sys.dont_write_bytecode=True;import patch
port,W=map(pathlib.Path,sys.argv[1:]);d=(port/'muppetmonster.exe').read_bytes();assert hashlib.sha256(d).hexdigest()==patch.PORT
n=[]
for i,(at,new) in enumerate(patch.changes(d)):
    (W/f'c{i}.bin').write_bytes(new);n.append(f'!insertmacro SPAN {at} c{i}.bin')
(W/'spans.nsh').write_text('\n'.join(n))
(W/'sums.nsh').write_text(f'!define PORT {patch.PORT}\n!define SDL {patch.SDL}\n!define NEW {hashlib.sha256(patch.patched(d)).hexdigest()}\n')
P
LC_ALL=en_US.UTF-8 makensis -V2 -INPUTCHARSET UTF8 -DW="$W" patch.nsi
