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

# Resolve pinned Rune checkout (from cargo metadata) and wasm-bindgen version (from Cargo.lock).
META_JSON="$WRKDIR/desktop-web-metadata.json"
cd "$ROOT"
"$CARGO" metadata --format-version=1 --offline --manifest-path Cargo.toml > "$META_JSON" 2>/dev/null || \
  "$CARGO" metadata --format-version=1 --manifest-path Cargo.toml > "$META_JSON"

RUNE_ROOT=$("$PYTHON" - "$META_JSON" <<'PY'
import json,os,sys
m=json.load(open(sys.argv[1]))
# rune-cli package manifest path is inside pinned rune checkout
for p in m['packages']:
    if p['name']=='rune-cli':
        print(os.path.dirname(os.path.dirname(p['manifest_path'])))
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

: "${RUNE_ROOT:?rune-cli checkout not found in cargo metadata}"
: "${WB_VER:?wasm-bindgen version not found}"

echo "==> rune checkout: $RUNE_ROOT"
echo "==> wasm-bindgen-cli version: $WB_VER"

# Build/install pinned wasm-bindgen-cli if missing or wrong.
WB_BIN="$CARGO_HOME/bin/wasm-bindgen"
if [ ! -x "$WB_BIN" ] || ! "$WB_BIN" --version 2>/dev/null | grep -q "$WB_VER"; then
  echo "==> building wasm-bindgen-cli $WB_VER"
  "$CARGO" install wasm-bindgen-cli --version "$WB_VER" --root "$CARGO_HOME" --locked
fi

# Build rune-cli (pinned checkout).
RUNE_CLI="$RUNE_ROOT/target/release/rune"
if [ ! -x "$RUNE_CLI" ]; then
  echo "==> building rune-cli"
  (cd "$RUNE_ROOT" && "$CARGO" build -p rune-cli --release)
fi

# 1) Build web wasm with split metadata.
echo "==> building opencode-web wasm (split metadata)"
cd "$ROOT"
RUSTFLAGS='--cfg getrandom_backend="wasm_js" -C target-feature=+simd128 --cfg rune_wasm_split -C link-arg=--emit-relocs -C link-arg=--no-merge-data-segments' \
  "$CARGO" build -p opencode-web --lib --target wasm32-unknown-unknown --release \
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
cp "$RUNE_ROOT/scripts/web-chunk-loader.mjs" "$NEXT/chunk-loader.js"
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

# Sidecars must already exist (built/provided); copy if present.
for f in highlights.wasm mermaid.wasm spell.wasm terminal.wasm; do
  if [ -f "$OUT/$f" ]; then cp "$OUT/$f" "$NEXT/$f"; fi
done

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
