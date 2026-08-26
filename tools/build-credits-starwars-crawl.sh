#!/usr/bin/env bash
set -euo pipefail

project_root=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)
source "$project_root/tools/watcom-env.sh"
export WATCOM="$watcom_root"
export INCLUDE="$watcom_root/h"
export PATH="$watcom_root/$watcom_bindir:$PATH"

output_dir="$project_root/build/dos"
log="$output_dir/WATCOM-SWCRAWL.LOG"
mkdir -p "$output_dir"
rm -f "$output_dir/SWCRAWL.EXE" "$log"

pushd "$output_dir" >/dev/null
if ! wcl -q -bt=dos -ms -3 -ox -s -k8192 -w4 -we \
    -i="$project_root/include" -fe=SWCRAWL.EXE \
    "$project_root/examples/credits_starwars_crawl.c" \
    "$project_root/src/credit_crawl.c" >"$log" 2>&1; then
    popd >/dev/null
    sed -n '1,200p' "$log" >&2
    exit 1
fi
popd >/dev/null

if [[ -s "$log" ]]; then
    cat "$log" >&2
    echo "Open Watcom produced diagnostics" >&2
    exit 1
fi
echo "DOS showcase: $output_dir/SWCRAWL.EXE"
