#!/usr/bin/env bash
set -euo pipefail

BUILDER_DIR="/home/uvite64/project/s666ln-6.18-builder-tmp"
KERNEL_DIR="/home/uvite64/project/android_common_kernel-6.18-lts"
MOD_DIR="/home/uvite64/project/android_kernel_devices_modules"

rm -rf "$BUILDER_DIR/kernel_overlay" "$BUILDER_DIR/modules_overlay"
mkdir -p "$BUILDER_DIR/kernel_overlay" "$BUILDER_DIR/modules_overlay"

while IFS= read -r rel; do
  [ -z "$rel" ] && continue
  [[ "$rel" == out/* || "$rel" == "out" ]] && continue
  mkdir -p "$BUILDER_DIR/kernel_overlay/$(dirname "$rel")"
  cp -a "$KERNEL_DIR/$rel" "$BUILDER_DIR/kernel_overlay/$rel"
done < <(git -C "$KERNEL_DIR" status --porcelain | awk '{print $2}')

while IFS= read -r rel; do
  [ -z "$rel" ] && continue
  case "$rel" in
    Kbuild.x6837.orig|x6837_mtk_dbg_stubs.c|Module.symvers|modules.order|.tmp_versions*) continue ;;
    *.o|*.ko|*.mod|*.mod.c|*.cmd|*.a|*.symvers) continue ;;
  esac
  if [ -d "$MOD_DIR/$rel" ]; then
    (
      cd "$MOD_DIR"
      find "$rel" -type f \
        ! -name '*.o' ! -name '*.ko' ! -name '*.mod' ! -name '*.mod.c' \
        ! -name '*.cmd' ! -name '*.a' ! -name 'Module.symvers' ! -name 'modules.order' \
        -exec cp --parents -a {} "$BUILDER_DIR/modules_overlay/" \;
    )
  elif [ -f "$MOD_DIR/$rel" ]; then
    mkdir -p "$BUILDER_DIR/modules_overlay/$(dirname "$rel")"
    cp -a "$MOD_DIR/$rel" "$BUILDER_DIR/modules_overlay/$rel"
  fi
done < <(git -C "$MOD_DIR" status --porcelain | awk '{print $2}')

echo "Synced overlays:"
du -sh "$BUILDER_DIR/kernel_overlay" "$BUILDER_DIR/modules_overlay"
