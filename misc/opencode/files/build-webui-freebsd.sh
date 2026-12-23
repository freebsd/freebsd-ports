#!/bin/sh
# WIP helper: build OpenCode desktop web bundle on FreeBSD (manual deps reduced).
# Keeps Rust and Zig external/manual as-is.
#
# Required (external/manual for now): Zig 0.17.1, Rust + wasm32-unknown-unknown target.
# Auto/port-provided by this script/Makefile: brotli, binaryen (wasm-opt), python3,
# node (from port), wasm-bindgen-cli (pinned to Cargo.lock version), rune-cli
# (built from pinned Rune checkout discovered via cargo metadata).
#
# Usage (after extract/patch in ports work dir):
#   WRKDIR=/usr/ports/misc/opencode/work \
#   WRKSRC=/usr/ports/misc/opencode/work/opencode-2.6.6 \
#   ZIG=/path/to/zig-0.17.1/zig \
#   sh /usr/ports/misc/opencode/files/build-webui-freebsd.sh
set -eu

: "${WRKDIR:?}" "${WRKSRC:?}" "${ZIG:?}"
NODE="${NODE:-/usr/local/bin/node}"
WASM_OPT="${WASM_OPT:-/usr/local/bin/wasm-opt}"
if [ ! -x "$WASM_OPT" ]; then
  # fallback to ports work build if present
  WASM_OPT="$(find /usr/ports/devel/binaryen/work -type f -name wasm-opt -perm -111 2>/dev/null | head -1 || true)"
fi
BROTLI="${BROTLI:-/usr/local/bin/brotli}"
PYTHON="${PYTHON:-/usr/local/bin/python3}"
CARGO="${CARGO:-/usr/local/bin/cargo}"

ROOT="$WRKSRC/packages/desktop"
OUT="$ROOT/target/web"
NEXT="$OUT.next"
SPLIT="$NEXT/.split"
WASM="$ROOT/target/wasm32-unknown-unknown/release/opencode_web.wasm"

# Isolate cargo config from fff vendored-crates config in work/.cargo/config.toml.
CFG="$WRKDIR/.cargo/config.toml"
CFG_BAK="$WRKDIR/.cargo/config.toml.bak.webui"
restore_cfg() {
  if [ -f "$CFG_BAK" ]; then mv -f "$CFG_BAK" "$CFG"; fi
}
trap restore_cfg EXIT INT TERM
if [ -f "$CFG" ]; then mv "$CFG" "$CFG_BAK"; fi

export HOME="${HOME:-$WRKDIR}"
export CARGO_HOME="${CARGO_HOME:-$WRKDIR/.cargo-home-web}"
mkdir -p "$CARGO_HOME"

# Optional vendoring for deterministic/offline builds (poudriere-safe, like 2.5.1 caches).
# Set VENDOR=1 to (re)generate vendor dir, OFFLINE=1 to build with --offline.
VENDOR_DIR="${VENDOR_DIR:-$WRKDIR/cargo-vendor-web}"
CARGO_CONFIG_VENDOR="${CARGO_CONFIG_VENDOR:-$WRKDIR/.cargo-config-web-vendor.toml}"
OFFLINE_FLAG=""
if [ "${OFFLINE:-0}" = "1" ]; then
  OFFLINE_FLAG="--offline"
  export CARGO_NET_OFFLINE=true
fi
if [ -f "$CARGO_CONFIG_VENDOR" ]; then
  mkdir -p "$CARGO_HOME"
  cp -f "$CARGO_CONFIG_VENDOR" "$CARGO_HOME/config.toml"
fi

# Resolve pinned Rune checkout (from cargo metadata) and wasm-bindgen version (from Cargo.lock).
META_JSON="$WRKDIR/desktop-web-metadata.json"
cd "$ROOT"
if [ "${OFFLINE:-0}" = "1" ]; then
  "$CARGO" metadata --format-version=1 --offline --manifest-path Cargo.toml > "$META_JSON"
else
  "$CARGO" metadata --format-version=1 --offline --manifest-path Cargo.toml > "$META_JSON" 2>/dev/null || \
    "$CARGO" metadata --format-version=1 --manifest-path Cargo.toml > "$META_JSON"
fi

RUNE_ROOT=$("$PYTHON" - "$META_JSON" <<'PY'
import json,os,sys
m=json.load(open(sys.argv[1]))
# find rune checkout root from any rune crate in metadata
for p in m['packages']:
    name=p.get('name','')
    if name=='rune-cli' or name=='rune-core' or name.startswith('rune-'):
        mp=p.get('manifest_path','')
        # manifest is usually <root>/crates/<name>/Cargo.toml
        root=os.path.dirname(os.path.dirname(mp))
        if os.path.basename(root)=='crates':
            root=os.path.dirname(root)
        if os.path.exists(os.path.join(root,'crates','rune-cli','Cargo.toml')) or os.path.exists(os.path.join(root,'scripts','web-chunk-loader.mjs')):
            print(root)
            break
PY
)
RUNE_THEME_DIR=$("$PYTHON" - "$META_JSON" <<'PY'
import json,os,sys
m=json.load(open(sys.argv[1]))
for p in m['packages']:
    if p['name']=='rune-theme-opencode':
        print(os.path.dirname(p['manifest_path']))
        break
PY
)
WB_VER=$("$PYTHON" - "$ROOT/Cargo.lock" <<'PY'
import sys
lock=open(sys.argv[1]).read()
# find wasm-bindgen package version
blocks=lock.split('[[package]]')
for b in blocks:
    if '\nname = "wasm-bindgen"\n' in b:
        for line in b.splitlines():
            if line.startswith('version = '):
                print(line.split('"')[1]); raise SystemExit
raise SystemExit('wasm-bindgen version not found')
PY
)

: "${WB_VER:?wasm-bindgen version not found}"

echo "==> rune checkout: ${RUNE_ROOT:-<not found; using sidecars>}"
echo "==> wasm-bindgen-cli version: $WB_VER"

# Build/install pinned wasm-bindgen-cli if missing or wrong.
WB_BIN="${WASM_BINDGEN_BIN:-$CARGO_HOME/bin/wasm-bindgen}"
if [ ! -x "$WB_BIN" ] && [ -n "${WEBUI_SIDECARS_DIR:-}" ] && [ -x "${WEBUI_SIDECARS_DIR}/bin/wasm-bindgen" ]; then
  WB_BIN="${WEBUI_SIDECARS_DIR}/bin/wasm-bindgen"
fi
if [ ! -x "$WB_BIN" ] || ! "$WB_BIN" --version 2>/dev/null | grep -q "$WB_VER"; then
  echo "==> building wasm-bindgen-cli $WB_VER"
  "$CARGO" install wasm-bindgen-cli --version "$WB_VER" --root "$CARGO_HOME" --locked $OFFLINE_FLAG
fi

# Build rune-cli (pinned checkout).
RUNE_CLI="${RUNE_CLI_BIN:-}"
if [ -z "$RUNE_CLI" ] && [ -n "$RUNE_ROOT" ] && [ -x "$RUNE_ROOT/target/release/rune" ]; then
  RUNE_CLI="$RUNE_ROOT/target/release/rune"
fi
if [ -z "$RUNE_CLI" ] && [ -n "${WEBUI_SIDECARS_DIR:-}" ] && [ -x "${WEBUI_SIDECARS_DIR}/bin/rune" ]; then
  RUNE_CLI="${WEBUI_SIDECARS_DIR}/bin/rune"
fi
if [ -z "$RUNE_CLI" ] || [ ! -x "$RUNE_CLI" ]; then
  if [ -z "$RUNE_ROOT" ]; then
    echo "ERROR: rune-cli not found (no RUNE_ROOT and no sidecar)" >&2
    exit 1
  fi
  echo "==> building rune-cli"
  (cd "$RUNE_ROOT" && "$CARGO" build -p rune-cli --release $OFFLINE_FLAG)
  RUNE_CLI="$RUNE_ROOT/target/release/rune"
fi

# Ensure wasm32 target is available (Rust/Zig themselves stay external as-is).
if ! "$CARGO" --version >/dev/null 2>&1; then echo "cargo not found" >&2; exit 1; fi
SYSROOT=$(rustc --print sysroot 2>/dev/null || true)
if [ -z "$SYSROOT" ] || [ ! -d "$SYSROOT/lib/rustlib/wasm32-unknown-unknown" ]; then
  # fallback check common location
  if [ ! -d "/usr/local/lib/rustlib/wasm32-unknown-unknown" ] && [ ! -d "$(rustc --print sysroot 2>/dev/null)/lib/rustlib/wasm32-unknown-unknown" ]; then
    echo "==> wasm32-unknown-unknown target missing" >&2
    if [ "${OFFLINE:-0}" != "1" ] && command -v rustup >/dev/null 2>&1; then
      rustup target add wasm32-unknown-unknown
    else
      echo "ERROR: wasm32-unknown-unknown target not installed (and no rustup/offline mode)." >&2
      echo "Install Rust wasm32 target (rust std for wasm32-unknown-unknown) and retry." >&2
      exit 1
    fi
  fi
fi

if [ "${VENDOR:-0}" = "1" ]; then
  echo "==> vendoring cargo deps to $VENDOR_DIR"
  rm -rf "$VENDOR_DIR"
  mkdir -p "$VENDOR_DIR"
  (cd "$ROOT" && "$CARGO" vendor --manifest-path Cargo.toml "$VENDOR_DIR" > "$CARGO_CONFIG_VENDOR")
  # also vendor rune tool manifests used for sidecars/rune-cli if present
  for mf in "$RUNE_ROOT/tools/mermaid-wasm/Cargo.toml" "$RUNE_ROOT/tools/spell-wasm/Cargo.toml" "$ROOT/tools/terminal-wasm/Cargo.toml"; do
    if [ -f "$mf" ]; then
      echo "==> vendoring $mf"
      "$CARGO" vendor --manifest-path "$mf" --sync "$mf" "$VENDOR_DIR" > "$CARGO_CONFIG_VENDOR.tmp" 2>/dev/null || true
    fi
  done
  export CARGO_CONFIG="$CARGO_CONFIG_VENDOR"
fi

# 1) Build web wasm with split metadata.
echo "==> building opencode-web wasm (split metadata)"
cd "$ROOT"
RUSTFLAGS='--cfg getrandom_backend="wasm_js" -C target-feature=+simd128 --cfg rune_wasm_split -C link-arg=--emit-relocs -C link-arg=--no-merge-data-segments' \
  "$CARGO" build -p opencode-web --lib --target wasm32-unknown-unknown --release $OFFLINE_FLAG \
  --config 'profile.release.opt-level="z"' \
  --config 'profile.release.lto="thin"' \
  --config 'profile.release.codegen-units=16' \
  --config 'profile.release.debug=0' \
  --config 'profile.release.strip="debuginfo"' \
  --config 'profile.release.incremental=false'

rm -rf "$NEXT"
mkdir -p "$NEXT" "$SPLIT"

# 2) Split + bindgen.
echo "==> rune split + wasm-bindgen"
"$RUNE_CLI" split "$WASM" --out-dir "$SPLIT" --pre-opt
MAIN=$("$PYTHON" -c "import json,os; m=json.load(open('$SPLIT/split-manifest.json')); print(m['main']['file'])")
"$WB_BIN" --target web --keep-lld-exports --out-dir "$NEXT" --out-name app "$SPLIT/$MAIN"

# 3) wasm-opt (optional but recommended).
if [ -n "$WASM_OPT" ] && [ -x "$WASM_OPT" ]; then
  echo "==> wasm-opt"
  "$WASM_OPT" -Oz -g --converge --enable-simd --enable-bulk-memory --enable-nontrapping-float-to-int --enable-sign-ext --enable-mutable-globals --enable-reference-types --enable-multivalue --enable-extended-const -o "$NEXT/app_bg.opt.wasm" "$NEXT/app_bg.wasm"
  mv "$NEXT/app_bg.opt.wasm" "$NEXT/app_bg.wasm"
  "$PYTHON" - "$SPLIT" "$WASM_OPT" <<'PY'
import json,os,subprocess,sys
split,wasm_opt=sys.argv[1],sys.argv[2]
m=json.load(open(os.path.join(split,'split-manifest.json')))
rels=[]
if m.get('shared') and m['shared'].get('file'): rels.append(m['shared']['file'])
for ch in m.get('chunks',[]):
  if ch.get('file'): rels.append(ch['file'])
for rel in rels:
  p=os.path.join(split,rel); tmp=p+'.opt'
  subprocess.check_call([wasm_opt,'-Oz','--converge','--enable-simd','--enable-bulk-memory','--enable-nontrapping-float-to-int','--enable-sign-ext','--enable-mutable-globals','--enable-reference-types','--enable-multivalue','--enable-extended-const','-o',tmp,p])
  os.replace(tmp,p)
PY
else
  echo "==> wasm-opt not found, skipping (install/build binaryen)"
fi

# 4) Warm + finalize split manifest.
echo "==> warm + finalize manifest"
"$NODE" "$ROOT/scripts/web-warm.mjs" "$NEXT/app_bg.wasm" "$ROOT/apps/web/warm.txt"
cp -f "$NEXT/app_bg.wasm" "$SPLIT/$MAIN"
"$RUNE_CLI" split --finalize-manifest "$SPLIT"
cp -f "$SPLIT/$MAIN" "$NEXT/app_bg.wasm"
"$PYTHON" - "$SPLIT" "$NEXT" <<'PY'
import json,os,shutil,hashlib,sys
split,nextd=sys.argv[1],sys.argv[2]
m=json.load(open(os.path.join(split,'split-manifest.json')))
rels=[]
if m.get('shared') and m['shared'].get('file'): rels.append(m['shared']['file'])
for ch in m.get('chunks',[]):
  if ch.get('file'): rels.append(ch['file'])
for rel in rels:
  shutil.copy2(os.path.join(split,rel), os.path.join(nextd,rel))
b=open(os.path.join(nextd,'app_bg.wasm'),'rb').read()
m['main']['file']='app_bg.wasm'; m['main']['raw_bytes']=len(b); m['main']['sha256']=hashlib.sha256(b).hexdigest()
def refresh(e):
  if not e or not e.get('file'): return
  p=os.path.join(nextd,e['file']); bb=open(p,'rb').read(); e['raw_bytes']=len(bb); e['sha256']=hashlib.sha256(bb).hexdigest()
refresh(m.get('shared'))
for ch in m.get('chunks',[]): refresh(ch)
open(os.path.join(nextd,'split-manifest.json'),'w').write(json.dumps(m,indent=2)+'\n')
PY

# 5) Chunk loader + static assets.
echo "==> chunk loader + assets"
CHUNK_LOADER="${CHUNK_LOADER:-}"
if [ -z "$CHUNK_LOADER" ] && [ -n "${WEBUI_SIDECARS_DIR:-}" ] && [ -f "${WEBUI_SIDECARS_DIR}/web-chunk-loader.mjs" ]; then
  CHUNK_LOADER="${WEBUI_SIDECARS_DIR}/web-chunk-loader.mjs"
fi
if [ -z "$CHUNK_LOADER" ] && [ -f "$RUNE_ROOT/scripts/web-chunk-loader.mjs" ]; then
  CHUNK_LOADER="$RUNE_ROOT/scripts/web-chunk-loader.mjs"
fi
if [ -z "$CHUNK_LOADER" ] || [ ! -f "$CHUNK_LOADER" ]; then
  echo "ERROR: web-chunk-loader.mjs not found" >&2
  exit 1
fi
cp "$CHUNK_LOADER" "$NEXT/chunk-loader.js"
mkdir -p "$NEXT/fonts" "$NEXT/spell" "$NEXT/assets" "$NEXT/i18n" "$NEXT/icons"
cp "$ROOT"/apps/web/fonts/*.woff2 "$NEXT/fonts/" 2>/dev/null || true
cp "$ROOT"/apps/desktop/assets/fonts/CommitMono-*.otf "$ROOT"/apps/desktop/assets/fonts/*-LICENSE.txt "$ROOT"/apps/desktop/assets/fonts/OpenMono-OFL.txt "$NEXT/fonts/" 2>/dev/null || true
cp "$ROOT"/apps/web/spell/*.aff "$ROOT"/apps/web/spell/*.dic "$ROOT"/apps/web/spell/*.LICENSE.txt "$NEXT/spell/" 2>/dev/null || true
cp "$ROOT/LICENSE" "$ROOT/THIRD_PARTY_NOTICES.md" "$NEXT/" 2>/dev/null || true
cp "$ROOT/apps/desktop/assets/themes.json" "$NEXT/" 2>/dev/null || true
cp "$ROOT/features/settings/assets/anomaly-brush.svg.body" "$NEXT/assets/" 2>/dev/null || true
"$NODE" "$ROOT/scripts/web-i18n.mjs" "$NEXT/i18n"
if [ -n "$RUNE_THEME_DIR" ] && [ -d "$RUNE_THEME_DIR" ]; then
  "$NODE" "$ROOT/scripts/web-icons.mjs" "$RUNE_THEME_DIR" "$NEXT/icons" || true
fi
"$NODE" "$ROOT/scripts/web-page.mjs" "$NEXT"

# 5b) Sidecar wasm (deterministic build/copy).
echo "==> sidecar wasm"
HIGHLIGHTS_SRC=$("$PYTHON" - "$META_JSON" <<'PY'
import json,os,sys
m=json.load(open(sys.argv[1]))
for p in m['packages']:
    if p['name']=='rune-highlights':
        print(os.path.join(os.path.dirname(p['manifest_path']),'vendor','highlights.wasm'))
        break
PY
)
if [ -n "$HIGHLIGHTS_SRC" ] && [ -f "$HIGHLIGHTS_SRC" ]; then
  cp "$HIGHLIGHTS_SRC" "$NEXT/highlights.wasm"
elif [ -f "$OUT/highlights.wasm" ]; then
  cp "$OUT/highlights.wasm" "$NEXT/highlights.wasm"
else
  echo "ERROR: highlights.wasm not found" >&2; exit 1
fi

build_sidecar() {
  name="$1"; manifest="$2"; out="$3"; maxmem="$4"; built_name="$5"
  if [ -f "$out" ]; then return 0; fi
  if [ ! -f "$manifest" ]; then
    if [ -f "$OUT/$(basename "$out")" ]; then cp "$OUT/$(basename "$out")" "$out"; return 0; fi
    echo "ERROR: missing $name manifest $manifest" >&2; exit 1
  fi
  target_dir="$WRKDIR/cargo-target-$name"
  echo "==> building $name"
  (cd "$(dirname "$manifest")" && \
    RUSTFLAGS="" CARGO_TARGET_WASM32_UNKNOWN_UNKNOWN_RUSTFLAGS="" \
    CARGO_ENCODED_RUSTFLAGS="$(printf '%s' "--remap-path-prefix=$(dirname "$(dirname "$manifest")")=/rune\x1f-C\x1flink-arg=--max-memory=$maxmem")" \
    "$CARGO" build --locked --release --target wasm32-unknown-unknown --manifest-path "$manifest" --target-dir "$target_dir" $OFFLINE_FLAG)
  built="$target_dir/wasm32-unknown-unknown/release/$built_name"
  [ -f "$built" ] || { echo "ERROR: missing built $name: $built" >&2; exit 1; }
  if [ -n "$WASM_OPT" ] && [ -x "$WASM_OPT" ]; then
    "$WASM_OPT" -Oz --converge --enable-bulk-memory --enable-nontrapping-float-to-int --enable-sign-ext --enable-mutable-globals --enable-reference-types --enable-multivalue -o "$out" "$built"
  else
    cp "$built" "$out"
  fi
}

# mermaid/spell sidecars from rune checkout tools
MERMAID_MANIFEST="$RUNE_ROOT/tools/mermaid-wasm/Cargo.toml"
SPELL_MANIFEST="$RUNE_ROOT/tools/spell-wasm/Cargo.toml"
SIDECARS_DIR="${WEBUI_SIDECARS_DIR:-}"
if [ -f "$RUNE_ROOT/crates/rune-mermaid/assets/mermaid.wasm" ]; then
  cp "$RUNE_ROOT/crates/rune-mermaid/assets/mermaid.wasm" "$NEXT/mermaid.wasm"
elif [ -n "$SIDECARS_DIR" ] && [ -f "$SIDECARS_DIR/mermaid.wasm" ]; then
  cp "$SIDECARS_DIR/mermaid.wasm" "$NEXT/mermaid.wasm"
else
  build_sidecar mermaid "$MERMAID_MANIFEST" "$NEXT/mermaid.wasm" 67108864 mermaid_wasm.wasm
fi
if [ -f "$RUNE_ROOT/crates/rune-spell/assets/spell.wasm" ]; then
  cp "$RUNE_ROOT/crates/rune-spell/assets/spell.wasm" "$NEXT/spell.wasm"
elif [ -n "$SIDECARS_DIR" ] && [ -f "$SIDECARS_DIR/spell.wasm" ]; then
  cp "$SIDECARS_DIR/spell.wasm" "$NEXT/spell.wasm"
else
  build_sidecar spell "$SPELL_MANIFEST" "$NEXT/spell.wasm" 268435456 spell_wasm.wasm
fi

# terminal sidecar (desktop tool; needs zig toolchain available as configured)
TERMINAL_MANIFEST="$ROOT/tools/terminal-wasm/Cargo.toml"
TERMINAL_TARGET="$WRKDIR/cargo-target-terminal-wasm"
if [ ! -f "$NEXT/terminal.wasm" ]; then
  if [ -f "$OUT/terminal.wasm" ]; then
    cp "$OUT/terminal.wasm" "$NEXT/terminal.wasm"
  elif [ -n "$SIDECARS_DIR" ] && [ -f "$SIDECARS_DIR/terminal.wasm" ]; then
    cp "$SIDECARS_DIR/terminal.wasm" "$NEXT/terminal.wasm"
  else
    echo "==> building terminal-wasm"
    (cd "$ROOT" && \
      RUSTFLAGS="" CARGO_TARGET_WASM32_UNKNOWN_UNKNOWN_RUSTFLAGS="" \
      CARGO_ENCODED_RUSTFLAGS="$(printf '%s' "--remap-path-prefix=$ROOT=/app\x1f-C\x1flink-arg=--max-memory=268435456")" \
      ZIG="$ZIG" CC_wasm32_unknown_unknown="$ZIG cc -target wasm32-freestanding" AR_wasm32_unknown_unknown="$ZIG ar" \
      "$CARGO" build --locked --release --target wasm32-unknown-unknown --manifest-path "$TERMINAL_MANIFEST" --target-dir "$TERMINAL_TARGET" $OFFLINE_FLAG)
    TERM_BUILT="$TERMINAL_TARGET/wasm32-unknown-unknown/release/terminal_wasm.wasm"
    [ -f "$TERM_BUILT" ] || { echo "ERROR: missing built terminal-wasm: $TERM_BUILT" >&2; exit 1; }
    if [ -n "$WASM_OPT" ] && [ -x "$WASM_OPT" ]; then
      "$WASM_OPT" -Oz --converge --enable-bulk-memory --enable-nontrapping-float-to-int --enable-sign-ext --enable-mutable-globals --enable-reference-types --enable-multivalue -o "$NEXT/terminal.wasm" "$TERM_BUILT"
    else
      cp "$TERM_BUILT" "$NEXT/terminal.wasm"
    fi
  fi
fi

# 6) Brotli precompress.
echo "==> brotli precompress"
"$PYTHON" - "$NEXT" "$BROTLI" <<'PY'
import os,subprocess,sys
root,brotli=sys.argv[1],sys.argv[2]
exts={'.wasm','.js','.html','.json','.webmanifest','.otf','.ttf','.dic','.aff','.md','.body','.psbcpack'}
for d,_,fs in os.walk(root):
  for name in sorted(fs):
    p=os.path.join(d,name)
    if os.path.splitext(name)[1] in exts and not name.endswith('.br'):
      out=p+'.br'
      if not os.path.exists(out):
        subprocess.check_call([brotli,'-q','11','-f','-o',out,p])
PY

rm -rf "$OUT"
mv "$NEXT" "$OUT"
echo "web bundle ready: $OUT"
