#!/usr/bin/env bash
set -euo pipefail

project_root=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)
source "$project_root/tools/watcom-env.sh"

tool_root="$project_root/.tools"
linux_installer_sha="e1bc4e88fa47191118f29e53731e7f4542803c7f4c503e15d72f1f571ac0832f"
snapshot_sha="6279e1bf7aea4ceba24539d7924f095142047fa55d352b3ba96f33c81ededd32"

if [[ -x "$watcom_root/$watcom_bindir/wcl" &&
      -x "$watcom_root/$watcom_bindir/wlink" ]]; then
    echo "Open Watcom: $watcom_root"
    exit 0
fi

mkdir -p "$tool_root"
case "$watcom_host" in
    linux-x64)
        archive="$tool_root/open-watcom-linux-x64"
        if [[ ! -f "$archive" ]]; then
            curl -fL --retry 2 -o "$archive" \
                "$watcom_release_base/open-watcom-2_0-c-linux-x64"
        fi
        watcom_verify_sha256 "$linux_installer_sha" "$archive"
        mkdir -p "$watcom_root"
        unzip -q -o "$archive" -d "$watcom_root"
        ;;
    macos-arm64|macos-x64)
        archive="$tool_root/ow-snapshot.tar.xz"
        if [[ ! -f "$archive" ]]; then
            curl -fL --retry 2 -o "$archive" \
                "$watcom_release_base/ow-snapshot.tar.xz"
        fi
        watcom_verify_sha256 "$snapshot_sha" "$archive"
        mkdir -p "$watcom_root"
        tar -xJf "$archive" -C "$watcom_root" --strip-components=1 \
            "./$watcom_bindir" ./h ./lib286 ./lib386
        xattr -dr com.apple.quarantine "$watcom_root" 2>/dev/null || true
        ;;
esac

chmod +x "$watcom_root/$watcom_bindir"/* 2>/dev/null || true
if [[ ! -x "$watcom_root/$watcom_bindir/wcl" ||
      ! -x "$watcom_root/$watcom_bindir/wlink" ]]; then
    echo "Open Watcom installation failed" >&2
    exit 1
fi

banner=$("$watcom_root/$watcom_bindir/wcl" 2>&1 || true)
if ! printf '%s' "$banner" | grep -q "Open Watcom"; then
    echo "Open Watcom is installed but cannot execute on this host" >&2
    exit 1
fi
echo "Open Watcom: installed $watcom_host host and DOS target"
