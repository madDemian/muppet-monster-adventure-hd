#!/bin/bash
# run.sh [program ...] : starts the game (or another Windows program) in the Wine of this folder
base="$(cd "$(dirname "$0")" && pwd)"
export WINEPREFIX="$base/prefix" WINEDEBUG="${WINEDEBUG:--all}" WINEDLLOVERRIDES="mscoree,mshtml="
export WINE_COMPATDB="exe=muppetmonster.exe;opengl=cgl"
cd "$base/game" || exit 1
[ $# -gt 0 ] && exec "$base/wine/bin/wine" "$@"
# one copy of the game at a time
if [ -f "$base/pid" ] && ps -p "$(cat "$base/pid")" -o command= 2>/dev/null | grep -qi muppetmonster; then exit 0; fi
echo $$ > "$base/pid"
exec "$base/wine/bin/wine" muppetmonster.exe > "$base/latest.log" 2>&1
