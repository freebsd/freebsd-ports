#!/bin/sh
# WIP helper: build OpenCode desktop web bundle on FreeBSD (manual deps).
# Not integrated into the port Makefile; requires:
# - Zig 0.17.1 (wasm build / terminal.wasm)
# - Rust toolchain with wasm32-unknown-unknown target
# - wasm-bindgen-cli (matching wasm-bindgen crate version)
# - rune-cli (`rune` binary) from the Rune checkout used by opencode desktop
# - binaryen (`wasm-opt`) optional but recommended
# - node, brotli
# - network access for cargo crates (or prepared cargo home)
#
# Usage (from ports work dir after extract/patch):
#   WRKDIR=/usr/ports/misc/opencode/work \
#   WRKSRC=/usr/ports/misc/opencode/work/opencode-2.6.6 \
#   ZIG=/path/to/zig-0.17.1/zig \
#   WASM_BINDGEN=/path/to/wasm-bindgen \
#   RUNE_CLI=/path/to/rune \
#   WASM_OPT=/path/to/wasm-opt \
#   sh files/build-webui-freebsd.sh
set -eu

: "${WRKDIR:?}" "${WRKSRC:?}" "${ZIG:?}" "${WASM_BINDGEN:?}" "${RUNE_CLI:?}"
WASM_OPT="${WASM_OPT:-}"
NODE="${NODE:-node}"
ROOT="$WRKSRC/packages/desktop"
OUT="$ROOT/target/web"
NEXT="$OUT.next"
SPLIT="$NEXT/.split"
WASM="$ROOT/target/wasm32-unknown-unknown/release/opencode_web.wasm"

# The opencode port uses a vendored-crates cargo config in work/.cargo/config.toml
# for fff; move it aside for desktop/rune cargo builds and restore after.
CFG="$WRKDIR/.cargo/config.toml"
CFG_BAK="$WRKDIR/.cargo/config.toml.bak.webui"
restore_cfg() {
  if [ -f "$CFG_BAK" ]; then mv -f "$CFG_BAK" "$CFG"; fi
}
trap restore_cfg EXIT INT TERM
if [ -f "$CFG" ]; then mv "$CFG" "$CFG_BAK"; fi

export HOME="${HOME:-$WRKDIR}"
export CARGO_HOME="${CARGO_HOME:-$WRKDIR/.cargo-home}"
mkdir -p "$CARGO_HOME"

# 1) Build web wasm with split metadata.
cd "$ROOT"
RUSTFLAGS='--cfg getrandom_backend="wasm_js" -C target-feature=+simd128 --cfg rune_wasm_split -C link-arg=--emit-relocs -C link-arg=--no-merge-data-segments' \
  cargo build -p opencode-web --lib --target wasm32-unknown-unknown --release \
  --config 'profile.release.opt-level="z"' \
  --config 'profile.release.lto="thin"' \
  --config 'profile.release.codegen-units=16' \
  --config 'profile.release.debug=0' \
  --config 'profile.release.strip="debuginfo"' \
  --config 'profile.release.incremental=false'

rm -rf "$NEXT"
mkdir -p "$NEXT" "$SPLIT"

# 2) Split + bindgen.
"$RUNE_CLI" split "$WASM" --out-dir "$SPLIT" --pre-opt
MAIN=$(python3 -c "import json,os; m=json.load(open('$SPLIT/split-manifest.json')); print(m['main']['file'])")
"$WASM_BINDGEN" --target web --keep-lld-exports --out-dir "$NEXT" --out-name app "$SPLIT/$MAIN"

# 3) wasm-opt (optional).
if [ -n "$WASM_OPT" ] && [ -x "$WASM_OPT" ]; then
  "$WASM_OPT" -Oz -g --converge --enable-simd --enable-bulk-memory --enable-nontrapping-float-to-int --enable-sign-ext --enable-mutable-globals --enable-reference-types --enable-multivalue --enable-extended-const -o "$NEXT/app_bg.opt.wasm" "$NEXT/app_bg.wasm"
  mv "$NEXT/app_bg.opt.wasm" "$NEXT/app_bg.wasm"
  python3 - "$SPLIT" "$WASM_OPT" <<'PY'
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
fi

# 4) Warm + finalize split manifest.
"$NODE" "$ROOT/scripts/web-warm.mjs" "$NEXT/app_bg.wasm" "$ROOT/apps/web/warm.txt"
cp -f "$NEXT/app_bg.wasm" "$SPLIT/$MAIN"
"$RUNE_CLI" split --finalize-manifest "$SPLIT"
cp -f "$SPLIT/$MAIN" "$NEXT/app_bg.wasm"
python3 - "$SPLIT" "$NEXT" <<'PY'
import json,os,shutil,hashlib,sys
split,nextd=sys.argv[1],sys.argv[2]
m=json.load(open(os.path.join(split,'split-manifest.json')))
rels=[]
if m.get('shared') and m['shared'].get('file'): rels.append(m['shared']['file'])
for ch in m.get('chunks',[]):
  if ch.get('file'): rels.append(ch['file'])
for rel in rels:
  shutil.copy2(os.path.join(split,rel), os.path.join(nextd,rel))
def sha256(p): return hashlib.sha256(open(p,'rb').read()).hexdigest()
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
: "${RUNE_ROOT:?set RUNE_ROOT to rune checkout for chunk-loader/icons/sidecars}"
cp "$RUNE_ROOT/scripts/web-chunk-loader.mjs" "$NEXT/chunk-loader.js"
mkdir -p "$NEXT/fonts" "$NEXT/spell" "$NEXT/assets" "$NEXT/i18n" "$NEXT/icons"
cp "$ROOT"/apps/web/fonts/*.woff2 "$NEXT/fonts/" 2>/dev/null || true
cp "$ROOT"/apps/desktop/assets/fonts/CommitMono-*.otf "$ROOT"/apps/desktop/assets/fonts/*-LICENSE.txt "$ROOT"/apps/desktop/assets/fonts/OpenMono-OFL.txt "$NEXT/fonts/" 2>/dev/null || true
cp "$ROOT"/apps/web/spell/*.aff "$ROOT"/apps/web/spell/*.dic "$ROOT"/apps/web/spell/*.LICENSE.txt "$NEXT/spell/" 2>/dev/null || true
cp "$ROOT/LICENSE" "$ROOT/THIRD_PARTY_NOTICES.md" "$NEXT/" 2>/dev/null || true
cp "$ROOT/apps/desktop/assets/themes.json" "$NEXT/" 2>/dev/null || true
cp "$ROOT/features/settings/assets/anomaly-brush.svg.body" "$NEXT/assets/" 2>/dev/null || true
"$NODE" "$ROOT/scripts/web-i18n.mjs" "$NEXT/i18n"
"$NODE" "$ROOT/scripts/web-page.mjs" "$NEXT"
# Sidecars (mermaid/spell/terminal/highlights) must be present in target/web; copy from previous OUT if rebuilding.
for f in highlights.wasm mermaid.wasm spell.wasm terminal.wasm; do
  if [ -f "$OUT/$f" ]; then cp "$OUT/$f" "$NEXT/$f"; fi
done

# 6) Brotli precompress.
python3 - "$NEXT" <<'PY'
import os,subprocess,sys
root=sys.argv[1]
exts={'.wasm','.js','.html','.json','.webmanifest','.otf','.ttf','.dic','.aff','.md','.body','.psbcpack'}
for d,_,fs in os.walk(root):
  for name in sorted(fs):
    p=os.path.join(d,name)
    if os.path.splitext(name)[1] in exts and not name.endswith('.br'):
      out=p+'.br'
      if not os.path.exists(out):
        subprocess.check_call(['brotli','-q','11','-f','-o',out,p])
PY

rm -rf "$OUT"
mv "$NEXT" "$OUT"
echo "web bundle ready: $OUT"
SH
chmod +x /usr/ports/misc/opencode/files/build-webui-freebsd.sh

