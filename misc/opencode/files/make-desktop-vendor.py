#!/usr/bin/env python3
"""Create the fetch-time offline cache for the Rune web UI build: cargo vendor
of packages/desktop, rune-cli, the guest wasm crates and the matching
wasm-bindgen-cli crate, plus the pinned Rune source checkout.

Usage: make-desktop-vendor.py <src-dir> <out-tarball>
"""
import os
import shutil
import subprocess
import sys
import tarfile
import tempfile


def run(cmd, **kw):
    print("+", " ".join(str(c) for c in cmd), flush=True)
    res = subprocess.run(cmd, **kw)
    if res.returncode != 0:
        raise SystemExit(f"command failed ({res.returncode}): {' '.join(str(c) for c in cmd)}")


def check_host():
    out = subprocess.run(["rustc", "--print", "target-list"], stdout=subprocess.PIPE, check=True)
    if b"wasm32-unknown-unknown" not in out.stdout:
        raise SystemExit("rustc does not know the wasm32-unknown-unknown target (build lang/rust with WASM)")


def version_of(path: str) -> str:
    with open(os.path.join(path, "Cargo.toml"), encoding="utf-8") as f:
        for line in f:
            if line.startswith("version = "):
                return line.split('"')[1]
    raise SystemExit(f"no version in {path}/Cargo.toml")


def merge_vendor(src: str, dst: str) -> None:
    """Copy crates from src into dst, using name-version dirs for version clashes."""
    for name in sorted(os.listdir(src)):
        s = os.path.join(src, name)
        d = os.path.join(dst, name)
        if not os.path.isdir(s):
            continue
        if not os.path.exists(d):
            shutil.copytree(s, d)
            continue
        if version_of(s) != version_of(d):
            multi = f"{name}-{version_of(s)}"
            if not os.path.exists(os.path.join(dst, multi)):
                shutil.copytree(s, os.path.join(dst, multi))


def vendor_manifest(manifest: str, out: str, cargo: str, cwd: str) -> None:
    run([cargo, "vendor", "--locked", "--manifest-path", manifest, out], cwd=cwd)


def lock_package_version(lock: str, package: str) -> str:
    """Return the locked version of package from a Cargo.lock."""
    name = None
    with open(lock, encoding="utf-8") as f:
        for line in f:
            line = line.strip()
            if line.startswith("name = "):
                name = line.split('"')[1]
            elif line.startswith("version = ") and name == package:
                return line.split('"')[1]
    raise SystemExit(f"no {package} in {lock}")


def fetch_wasm_bindgen_cli(work: str, version: str) -> str:
    """Download and unpack the wasm-bindgen-cli crate of the given version."""
    import urllib.request
    url = f"https://static.crates.io/crates/wasm-bindgen-cli/wasm-bindgen-cli-{version}.crate"
    archive = os.path.join(work, f"wasm-bindgen-cli-{version}.crate")
    print(f"+ fetch {url}", flush=True)
    urllib.request.urlretrieve(url, archive)
    src = os.path.join(work, "wasm-bindgen-cli")
    with tarfile.open(archive, "r:gz") as tf:
        tf.extractall(work)
    os.rename(os.path.join(work, f"wasm-bindgen-cli-{version}"), src)
    os.remove(archive)
    return src


def main() -> int:
    srcdir = os.path.abspath(sys.argv[1])
    out_tarball = os.path.abspath(sys.argv[2])
    cargo = os.environ.get("CARGO", "cargo")
    git = os.environ.get("GIT", "git")
    desktop = os.path.join(srcdir, "packages", "desktop")

    check_host()

    work = tempfile.mkdtemp(prefix="opencode-vendor-")
    try:
        vendor = os.path.join(work, "vendor")
        os.makedirs(os.path.join(vendor, ".keep"), exist_ok=True)
        rune_src = os.path.join(work, "rune-src")
        run([git, "clone", "--quiet", "--no-checkout", "--filter=blob:none",
             "https://github.com/anomalyco/rune", rune_src])
        want = None
        with open(os.path.join(desktop, "Cargo.toml"), encoding="utf-8") as f:
            for line in f:
                if 'git = "https://github.com/anomalyco/rune"' in line and "rev =" in line:
                    want = line.split('rev = "')[1].split('"')[0]
                    break
        if not want:
            raise SystemExit("no rune git rev in packages/desktop/Cargo.toml")
        run([git, "-C", rune_src, "fetch", "--quiet", "--depth=1", "origin", want])
        run([git, "-C", rune_src, "checkout", "--quiet", "FETCH_HEAD"])

        tmp = os.path.join(work, "v")
        vendor_manifest(os.path.join(desktop, "Cargo.toml"), tmp, cargo, desktop)
        merge_vendor(tmp, vendor)
        shutil.rmtree(tmp)

        # rune-cli lives in the Rune workspace and has its own lock file.
        tmp = os.path.join(work, "v")
        vendor_manifest(os.path.join(rune_src, "Cargo.toml"), tmp, cargo, rune_src)
        merge_vendor(tmp, vendor)
        shutil.rmtree(tmp)

        # Guest wasm crates: mermaid-wasm, spell-wasm (Rune tools) and terminal-wasm (OpenCode).
        for manifest, cwd in [
            (os.path.join(rune_src, "tools", "mermaid-wasm", "Cargo.toml"),
             os.path.join(rune_src, "tools", "mermaid-wasm")),
            (os.path.join(rune_src, "tools", "spell-wasm", "Cargo.toml"),
             os.path.join(rune_src, "tools", "spell-wasm")),
            (os.path.join(desktop, "tools", "terminal-wasm", "Cargo.toml"),
             os.path.join(desktop, "tools", "terminal-wasm")),
        ]:
            tmp = os.path.join(work, "v")
            vendor_manifest(manifest, tmp, cargo, cwd)
            if os.path.isdir(tmp):
                merge_vendor(tmp, vendor)
                shutil.rmtree(tmp)

        # wasm-bindgen-cli must match the wasm-bindgen crate in the desktop lock.
        wbg_version = lock_package_version(os.path.join(desktop, "Cargo.lock"), "wasm-bindgen")
        print(f"wasm-bindgen version: {wbg_version}")
        wbg_src = fetch_wasm_bindgen_cli(work, wbg_version)
        tmp = os.path.join(work, "v")
        vendor_manifest(os.path.join(wbg_src, "Cargo.toml"), tmp, cargo, wbg_src)
        merge_vendor(tmp, vendor)
        shutil.rmtree(tmp)

        os.rmdir(os.path.join(vendor, ".keep"))
        # Drop .git from rune-src: cargo only needs the workspace; the checkout
        # is used for tools/scripts/themes staging.
        shutil.rmtree(os.path.join(rune_src, ".git"), ignore_errors=True)
        # Keep rune-src and wasm-bindgen-cli intact: they hold tools/scripts/themes
        # and the CLI source to build against the matching lock pins.
        with tarfile.open(out_tarball, "w:gz") as tf:
            tf.add(vendor, arcname="vendor")
            tf.add(rune_src, arcname="rune-src")
            tf.add(wbg_src, arcname="wasm-bindgen-cli")
        print(f"wrote {out_tarball} ({os.path.getsize(out_tarball)} bytes)")
    finally:
        shutil.rmtree(work, ignore_errors=True)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
