#!/usr/bin/env bash
set -euo pipefail

BUILDER_DIR="/home/uvite64/project/s666ln-6.18-builder-tmp"
KERNEL_DIR="/home/uvite64/project/android_kernel_itel_S666LN"
MOD_DIR="/home/uvite64/project/android_kernel_devices_modules_itel_S666LN"

rm -rf "$BUILDER_DIR/kernel_overlay" "$BUILDER_DIR/modules_overlay"
mkdir -p "$BUILDER_DIR/kernel_overlay" "$BUILDER_DIR/modules_overlay"

# Sync modified + untracked kernel files (excluding out/)
while IFS= read -r rel; do
  [ -z "$rel" ] && continue
  [[ "$rel" == out/* || "$rel" == "out" ]] && continue
  mkdir -p "$BUILDER_DIR/kernel_overlay/$(dirname "$rel")"
  cp -a "$KERNEL_DIR/$rel" "$BUILDER_DIR/kernel_overlay/$rel"
done < <(git -C "$KERNEL_DIR" status --porcelain | awk '{print $2}')

# Sync modified + untracked module files (excluding Kbuild.x6837.orig)
while IFS= read -r rel; do
  [ -z "$rel" ] && continue
  [[ "$rel" == "Kbuild.x6837.orig" ]] && continue
  mkdir -p "$BUILDER_DIR/modules_overlay/$(dirname "$rel")"
  cp -a "$MOD_DIR/$rel" "$BUILDER_DIR/modules_overlay/$rel"
done < <(git -C "$MOD_DIR" status --porcelain | awk '{print $2}')

echo "Synced overlays:"
du -sh "$BUILDER_DIR/kernel_overlay" "$BUILDER_DIR/modules_overlay"
