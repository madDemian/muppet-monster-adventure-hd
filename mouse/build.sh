#!/bin/bash
# build.sh SDL2-original.dll OUT_DIR : OUT_DIR gets SDL2.dll (mouse, F6, sound) and SDL2real.dll (untouched)
set -e; here="$(cd "$(dirname "$0")" && pwd)"; t="$(mktemp -d)"; P=x86_64-w64-mingw32
$P-objdump -p "$1" | python3 -c "
import sys,re
s=sys.stdin.read();s=s[s.index('[Ordinal/Name Pointer] Table'):]
n=re.findall(r'^\s*\[\s*\d+\].*?\s(\w+)\s*$',s.split('\n\n')[0],re.M);assert len(n)>600,len(n)
mine={'SDL_GetKeyboardState':'my_GetKeyboardState','SDL_PollEvent':'my_PollEvent','SDL_OpenAudioDevice':'my_OpenAudioDevice'};assert all(m in n for m in mine)
open('$t/out.def','w').write('LIBRARY SDL2.dll\nEXPORTS\n'+''.join(f'{x} = {mine[x]}\n' if x in mine else f'{x} = SDL2real.{x}\n' for x in n))
open('$t/in.def','w').write('LIBRARY SDL2real.dll\nEXPORTS\n'+'\n'.join(n)+'\nreal_GetKeyboardState == SDL_GetKeyboardState\nreal_PollEvent == SDL_PollEvent\nreal_OpenAudioDevice == SDL_OpenAudioDevice\n');print(len(n),'exports')"
$P-dlltool -d "$t/in.def" -l "$t/libreal.a"
$P-gcc -O2 -Wall -shared -s -static-libgcc -o "$2/SDL2.dll" "$here/mouse.c" "$t/out.def" "$t/libreal.a" -lwinmm
cp "$1" "$2/SDL2real.dll"; rm "$t"/*; rmdir "$t"
