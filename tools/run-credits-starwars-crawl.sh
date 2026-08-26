#!/usr/bin/env bash
set -euo pipefail

project_root=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)
if ! command -v dosbox-x >/dev/null 2>&1; then
    echo "dosbox-x is required to run the credit-crawl showcase" >&2
    exit 1
fi

exec dosbox-x -fastlaunch \
    -set "sdl fullscreen=false" \
    -set "sdl output=surface" \
    -set "dosbox machine=svga_s3" \
    -set "dosbox quit warning=false" \
    -set "cpu core=normal" \
    -set "cpu cputype=386" \
    -set "cpu cycles=max" \
    -set "midi mididevice=none" \
    -c "mount c \"$project_root/build/dos\"" \
    -c "c:" -c "SWCRAWL.EXE" -c "exit"
