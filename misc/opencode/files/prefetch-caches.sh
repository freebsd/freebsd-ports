#!/bin/sh
set -eu

# Prefetch/generate opencode port caches into DISTDIR (run intentionally, outside poudriere build).
# Usage:
#   cd /usr/ports/misc/opencode && sh files/prefetch-caches.sh
# Env overrides:
#   DISTDIR DIST_SUBDIR DISTVERSION BUN ZIG FORCE=1 WRKDIR TMPDIR

PORTDIR=${PORTDIR:-$(pwd)}
: "${DISTDIR:=$(make -C "$PORTDIR" -V DISTDIR)}"
: "${DIST_SUBDIR:=$(make -C "$PORTDIR" -V DIST_SUBDIR)}"
: "${DISTVERSION:=$(make -C "$PORTDIR" -V DISTVERSION)}"
: "${BUN:=$(make -C "$PORTDIR" -V BUN)}"
: "${ZIG:=$(make -C "$PORTDIR" -V ZIG)}"
: "${GHOSTTY_REVISION:=$(make -C "$PORTDIR" -V GHOSTTY_REVISION)}"
: "${DISTFILE_DEFAULT:=$(make -C "$PORTDIR" -V DISTFILE_DEFAULT)}"
: "${DISTFILE_ghostty:=$(make -C "$PORTDIR" -V DISTFILE_ghostty)}"

WRK=${WRKDIR:-$(mktemp -d "${TMPDIR:-/tmp}/opencode-prefetch.XXXXXX")}
CACHE_ROOT="$DISTDIR/$DIST_SUBDIR"
mkdir -p "$CACHE_ROOT"

BUN_CACHE="$CACHE_ROOT/opencode-bun-cache-$DISTVERSION.tar.gz"
WASM_CACHE="$CACHE_ROOT/opencode-webui-wasm-$DISTVERSION.tar.gz"
ZIG_CACHE="$CACHE_ROOT/opencode-pty-zig-cache-$DISTVERSION.tar.gz"

have() { [ -f "$1" ] && [ "${FORCE:-0}" != "1" ]; }

echo "PORTDIR=$PORTDIR"
echo "DISTDIR=$DISTDIR"
echo "CACHE_ROOT=$CACHE_ROOT"
echo "WRK=$WRK"

# Ensure main/ghostty distfiles exist (normal ports distfiles).
for f in "$DISTFILE_DEFAULT" "$DISTFILE_ghostty"; do
  if [ ! -f "$CACHE_ROOT/$f" ]; then
    echo "==> distfile missing ($f), running 'make fetch' in port"
    (cd "$PORTDIR" && make fetch)
    break
  fi
done

mkdir -p "$WRK"

if have "$BUN_CACHE"; then
  echo "==> bun cache exists: $BUN_CACHE"
else
  echo "==> building bun install cache"
  rm -rf "$WRK/gen" "$WRK/bun-cache"
  mkdir -p "$WRK/gen" "$WRK/bun-cache"
  tar xf "$CACHE_ROOT/$DISTFILE_DEFAULT" -C "$WRK/gen"
  (cd "$WRK/gen/opencode-$DISTVERSION" && BUN_INSTALL_CACHE_DIR="$WRK/bun-cache" "$BUN" install --frozen-lockfile)
  tar czf "$BUN_CACHE" -C "$WRK/bun-cache" .
  echo "==> wrote $BUN_CACHE"
fi

if have "$WASM_CACHE"; then
  echo "==> webui wasm cache exists: $WASM_CACHE"
else
  echo "==> building webui wasm cache"
  rm -rf "$WRK/gen-webui"
  mkdir -p "$WRK/gen-webui"
  cp "$PORTDIR/files/webui-wasm-package.json" "$WRK/gen-webui/package.json"
  (cd "$WRK/gen-webui" && BUN_INSTALL_CACHE_DIR="$WRK/bun-cache" "$BUN" install)
  tar czf "$WASM_CACHE" -C "$WRK/gen-webui" node_modules
  echo "==> wrote $WASM_CACHE"
fi

if have "$ZIG_CACHE"; then
  echo "==> zig cache exists: $ZIG_CACHE"
else
  echo "==> building zig/ghostty dependency cache (downloads Zig packages; run intentionally)"
  rm -rf "$WRK/gen-ghostty" "$WRK/zig-pty-cache"
  mkdir -p "$WRK/gen-ghostty" "$WRK/zig-pty-cache/p"
  tar xf "$CACHE_ROOT/$DISTFILE_ghostty" -C "$WRK/gen-ghostty"
  # preseed any existing zig-cache/p files if present
  if [ -d "$CACHE_ROOT/zig-cache/p" ]; then
    cp "$CACHE_ROOT"/zig-cache/p/* "$WRK/zig-pty-cache/p/" 2>/dev/null || true
  fi
  (cd "$WRK/gen-ghostty/ghostty-$GHOSTTY_REVISION" && ZIG_GLOBAL_CACHE_DIR="$WRK/zig-pty-cache" "$ZIG" build --fetch=all)
  tar czf "$ZIG_CACHE" -C "$WRK/zig-pty-cache" .
  echo "==> wrote $ZIG_CACHE"
fi

echo "==> done"
ls -lh "$BUN_CACHE" "$WASM_CACHE" "$ZIG_CACHE"
