// Runtime split-chunk loader for `scripts/web-build.sh --split`.
// Installs `window.__runeSplitLoad` so lazy chunks share `main`'s linear memory,
// indirect function table, stack pointer, and exported shims while keeping all
// `wasm-bindgen` JS snippet imports inside `app.js`.

export const SPLIT_LOAD_GLOBAL = '__runeSplitLoad';
export const SPLIT_PREFETCH_GLOBAL = '__runeSplitPrefetch';
export const SPLIT_CHUNKS_GLOBAL = '__runeSplitChunks';
export const BUILD_ID_GLOBAL = '__runeBuildId';
export const MAIN_IMPORT_MODULE = '__rune_main';
export const SHARED_IMPORT_MODULE = '__rune_shared';
export const BUILD_ID_SECTION = 'rune_build_id';
export const DEFAULT_TIMEOUT_MS = 30_000;

const SPLIT_MANIFEST = null;
const publishedBuildIds = new WeakMap();

const utf8Decoder = new TextDecoder('utf-8', { fatal: false });

export class SplitLoadError extends Error {
    constructor(code, message, details = {}) {
        super(message);
        this.name = 'SplitLoadError';
        this.code = code;
        if (details.status !== undefined) this.status = details.status;
        if (details.expected !== undefined) this.expected = details.expected;
        if (details.found !== undefined) this.found = details.found;
        if (details.cause !== undefined) this.cause = details.cause;
    }
}

function resolveGlobal(options) {
    const target = options.global !== undefined
        ? options.global
        : (typeof globalThis.window !== 'undefined' ? globalThis.window : globalThis);
    return target && typeof target === 'object' ? target : null;
}

function validateRelativeFile(file) {
    if (
        typeof file !== 'string'
        || !file
        || file.includes('/')
        || file.includes('\\')
        || file === '.'
        || file === '..'
        || file.includes('..')
    ) {
        throw new SplitLoadError('COMPILE', `Unsafe chunk filename in split manifest: ${String(file)}`);
    }
    return file;
}

function resolveAssetUrl(file, { baseUrl, cacheBust } = {}) {
    validateRelativeFile(file);
    let url;
    if (baseUrl !== undefined && baseUrl !== null && baseUrl !== '') {
        const base = String(baseUrl).endsWith('/') ? String(baseUrl) : `${baseUrl}/`;
        url = `${base}${file}`;
    } else {
        url = new URL(`./${file}`, import.meta.url).href;
    }
    if (cacheBust !== undefined && cacheBust !== null && cacheBust !== '') {
        const sep = url.includes('?') ? '&' : '?';
        url = `${url}${sep}v=${encodeURIComponent(String(cacheBust))}`;
    }
    return url;
}

function readVarUint32(bytes, offset, end) {
    let value = 0;
    let shift = 0;
    let pos = offset;
    for (let i = 0; i < 5; i++) {
        if (pos >= end) return null;
        const byte = bytes[pos++];
        if (i === 4 && (byte & 0xf0) !== 0) return null;
        value |= (byte & 0x7f) << shift;
        if ((byte & 0x80) === 0) return { value: value >>> 0, nextOffset: pos };
        shift += 7;
    }
    return null;
}

/**
 * Extracts the UTF-8 `rune_build_id` custom section directly from raw WebAssembly bytes,
 * or returns `null` if absent or malformed.
 */
export function readBuildIdFromBytes(raw) {
    const bytes = raw instanceof Uint8Array ? raw : new Uint8Array(raw);
    if (
        bytes.length < 8
        || bytes[0] !== 0x00 || bytes[1] !== 0x61 || bytes[2] !== 0x73 || bytes[3] !== 0x6d
        || bytes[4] !== 0x01 || bytes[5] !== 0x00 || bytes[6] !== 0x00 || bytes[7] !== 0x00
    ) {
        return null;
    }
    let pos = 8;
    while (pos < bytes.length) {
        const id = bytes[pos++];
        const sz = readVarUint32(bytes, pos, bytes.length);
        if (!sz) return null;
        const payloadStart = sz.nextOffset;
        const payloadEnd = payloadStart + sz.value;
        if (payloadEnd > bytes.length) return null;
        if (id === 0) {
            const nameLen = readVarUint32(bytes, payloadStart, payloadEnd);
            if (!nameLen) return null;
            const nameEnd = nameLen.nextOffset + nameLen.value;
            if (nameEnd > payloadEnd) return null;
            const secName = utf8Decoder.decode(bytes.subarray(nameLen.nextOffset, nameEnd));
            if (secName === BUILD_ID_SECTION) {
                const text = utf8Decoder.decode(bytes.subarray(nameEnd, payloadEnd)).trim();
                return text || null;
            }
        }
        pos = payloadEnd;
    }
    return null;
}

/**
 * Builds the `__rune_main` import namespace from `main`'s WebAssembly exports,
 * forwarding `memory`, `__indirect_function_table`, `__stack_pointer`, and all
 * exported cross-module functions, globals, and shims.
 */
export function buildMainImportObject(mainExports, extraMainImports = null) {
    if (!mainExports || typeof mainExports !== 'object') {
        throw new TypeError('buildMainImportObject requires main WebAssembly exports');
    }
    const ns = Object.create(null);
    if (extraMainImports && typeof extraMainImports === 'object') {
        for (const key of Object.keys(extraMainImports)) {
            ns[key] = extraMainImports[key];
        }
    }
    for (const key of Object.keys(mainExports)) {
        ns[key] = mainExports[key];
    }
    for (const coreKey of ['memory', '__indirect_function_table', '__stack_pointer']) {
        if (coreKey in mainExports) {
            ns[coreKey] = mainExports[coreKey];
        }
    }
    return ns;
}

/**
 * Reads the UTF-8 `rune_build_id` custom section from a compiled `WebAssembly.Module`,
 * or returns `null` when the section is absent.
 */
export function readBuildIdFromModule(wasmModule) {
    if (!wasmModule || typeof WebAssembly.Module.customSections !== 'function') {
        return null;
    }
    const sections = WebAssembly.Module.customSections(wasmModule, BUILD_ID_SECTION);
    if (!sections || sections.length === 0) return null;
    const text = utf8Decoder.decode(new Uint8Array(sections[0])).trim();
    return text || null;
}

function findChunkEntry(manifest, chunkName) {
    if (chunkName === 'shared') {
        return manifest?.shared ?? null;
    }
    const chunks = Array.isArray(manifest?.chunks) ? manifest.chunks : [];
    for (const chunk of chunks) {
        if (chunk?.name === chunkName) return chunk;
    }
    for (const chunk of chunks) {
        if (Array.isArray(chunk?.split_points) && chunk.split_points.includes(chunkName)) {
            return chunk;
        }
    }
    return null;
}

/**
 * Single end-to-end deadline spanning manifest fetch, main readiness, fetch headers,
 * response body read, integrity verification, compilation, and instantiation.
 */
function createDeadline(timeoutMs, label) {
    const controller = typeof AbortController === 'function' ? new AbortController() : null;
    let timer = null;
    let settled = false;
    let settledError = null;
    let rejectDeadline = null;
    const promise = new Promise((_, reject) => {
        rejectDeadline = reject;
    });
    promise.catch(() => {});

    const fail = (err) => {
        if (settled) return;
        settled = true;
        settledError = err;
        if (timer !== null) {
            clearTimeout(timer);
            timer = null;
        }
        try {
            controller?.abort(err);
        } catch {
            // Ignore abort errors on custom fetch mocks.
        }
        rejectDeadline(err);
    };

    if (timeoutMs > 0) {
        timer = setTimeout(() => {
            fail(new SplitLoadError('TIMEOUT', `Timed out ${label} after ${timeoutMs}ms`));
        }, timeoutMs);
    }

    return {
        signal: controller?.signal,
        isTimedOut: () => settled,
        error: () => settledError,
        race(workPromise) {
            if (settled) return Promise.reject(settledError);
            return Promise.race([workPromise, promise]);
        },
        cancel(err) {
            fail(err);
        },
        clear() {
            if (timer !== null) {
                clearTimeout(timer);
                timer = null;
            }
        },
    };
}

async function fetchWithDeadline(fetchImpl, url, deadline) {
    if (deadline.isTimedOut()) {
        throw deadline.error();
    }
    try {
        const init = deadline.signal ? { signal: deadline.signal } : undefined;
        return await deadline.race(Promise.resolve().then(() => fetchImpl(url, init)));
    } catch (error) {
        if (deadline.isTimedOut()) {
            throw deadline.error();
        }
        if (error instanceof SplitLoadError) {
            throw error;
        }
        throw new SplitLoadError('FETCH', `Failed to fetch split asset ${url}: ${error?.message ?? error}`, {
            status: 0,
            cause: error,
        });
    }
}

async function readResponseBytes(response, url, deadline) {
    if (!response || !response.ok) {
        const status = typeof response?.status === 'number' ? response.status : 0;
        throw new SplitLoadError('FETCH', `HTTP ${status} fetching split asset ${url}`, { status });
    }
    let buf;
    try {
        buf = await deadline.race(Promise.resolve().then(() => response.arrayBuffer()));
    } catch (error) {
        if (deadline.isTimedOut()) {
            throw deadline.error();
        }
        if (error instanceof SplitLoadError) {
            throw error;
        }
        throw new SplitLoadError('FETCH', `Failed reading bytes from ${url}: ${error?.message ?? error}`, {
            status: response.status ?? 0,
            cause: error,
        });
    }
    return buf instanceof Uint8Array ? buf : new Uint8Array(buf);
}

const SHA256_K = new Uint32Array([
    0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
    0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
    0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
    0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
    0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
    0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
    0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
    0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2,
]);

/**
 * Pure-JS FIPS 180-4 SHA-256 fallback used whenever WebCrypto (`crypto.subtle`)
 * is unavailable (for example in non-HTTPS localhost or HTTP dev contexts).
 */
export function sha256PureJs(raw) {
    const data = raw instanceof Uint8Array ? raw : new Uint8Array(raw);
    const bitLen = data.length * 8;
    const paddedLen = (data.length + 9 + 63) & ~63;
    const buf = new Uint8Array(paddedLen);
    buf.set(data);
    buf[data.length] = 0x80;
    const view = new DataView(buf.buffer);
    view.setUint32(paddedLen - 8, Math.floor(bitLen / 0x100000000), false);
    view.setUint32(paddedLen - 4, bitLen >>> 0, false);

    let h0 = 0x6a09e667, h1 = 0xbb67ae85, h2 = 0x3c6ef372, h3 = 0xa54ff53a;
    let h4 = 0x510e527f, h5 = 0x9b05688c, h6 = 0x1f83d9ab, h7 = 0x5be0cd19;
    const w = new Uint32Array(64);
    for (let off = 0; off < paddedLen; off += 64) {
        for (let i = 0; i < 16; i++) w[i] = view.getUint32(off + i * 4, false);
        for (let i = 16; i < 64; i++) {
            const s0 = ((w[i - 15] >>> 7) | (w[i - 15] << 25)) ^ ((w[i - 15] >>> 18) | (w[i - 15] << 14)) ^ (w[i - 15] >>> 3);
            const s1 = ((w[i - 2] >>> 17) | (w[i - 2] << 15)) ^ ((w[i - 2] >>> 19) | (w[i - 2] << 13)) ^ (w[i - 2] >>> 10);
            w[i] = (w[i - 16] + s0 + w[i - 7] + s1) >>> 0;
        }
        let a = h0, b = h1, c = h2, d = h3, e = h4, f = h5, g = h6, h = h7;
        for (let i = 0; i < 64; i++) {
            const S1 = ((e >>> 6) | (e << 26)) ^ ((e >>> 11) | (e << 21)) ^ ((e >>> 25) | (e << 7));
            const ch = (e & f) ^ (~e & g);
            const t1 = (h + S1 + ch + SHA256_K[i] + w[i]) >>> 0;
            const S0 = ((a >>> 2) | (a << 30)) ^ ((a >>> 13) | (a << 19)) ^ ((a >>> 22) | (a << 10));
            const maj = (a & b) ^ (a & c) ^ (b & c);
            const t2 = (S0 + maj) >>> 0;
            h = g; g = f; f = e; e = (d + t1) >>> 0;
            d = c; c = b; b = a; a = (t1 + t2) >>> 0;
        }
        h0 = (h0 + a) >>> 0; h1 = (h1 + b) >>> 0; h2 = (h2 + c) >>> 0; h3 = (h3 + d) >>> 0;
        h4 = (h4 + e) >>> 0; h5 = (h5 + f) >>> 0; h6 = (h6 + g) >>> 0; h7 = (h7 + h) >>> 0;
    }
    return [h0, h1, h2, h3, h4, h5, h6, h7].map((v) => v.toString(16).padStart(8, '0')).join('');
}

async function sha256Hex(bytes, deadline, cryptoObj = globalThis.crypto) {
    const subtle = cryptoObj?.subtle;
    if (subtle && typeof subtle.digest === 'function') {
        try {
            const digest = await deadline.race(subtle.digest('SHA-256', bytes));
            const view = new Uint8Array(digest);
            let hex = '';
            for (let i = 0; i < view.length; i++) {
                hex += view[i].toString(16).padStart(2, '0');
            }
            return hex;
        } catch (error) {
            if (deadline.isTimedOut()) throw deadline.error();
        }
    }
    return sha256PureJs(bytes);
}

/**
 * Creates a split-chunk loader and installs `window.__runeSplitLoad` on the target global.
 * Call `bindMain(mainExports, { mainModule })` once `init()` resolves so chunks can bind
 * `main`'s memory, table, stack pointer, exported shims, and embedded `rune_build_id`.
 */
export function createSplitLoader(options = {}) {
    const fetchImpl = options.fetch ?? globalThis.fetch?.bind(globalThis);
    const cryptoObj = options.crypto !== undefined ? options.crypto : globalThis.crypto;
    const defaultTimeoutMs = options.timeoutMs ?? DEFAULT_TIMEOUT_MS;
    const target = resolveGlobal(options);
    const loaded = new Map();
    const inflight = new Map();
    const compiled = new Map();
    const compiling = new Map();
    const activeDeadlines = new Set();

    let epoch = 0;
    let manifestValue = options.manifest ?? SPLIT_MANIFEST;
    let manifestPromise = null;
    let mainImportObj = null;
    let mainModuleRef = options.mainModule ?? null;
    let mainBytesRef = options.mainBytes ?? null;
    let mainBuildIdKnown = options.mainBuildId !== undefined ? (options.mainBuildId || null) : undefined;
    let mainBuildIdVerified = false;
    let mainWasmFetchPromise = null;
    let publishedBuildId = null;
    let destroyed = false;
    let resolveMainReady;
    const mainReady = new Promise((resolve) => {
        resolveMainReady = resolve;
    });

    function publishBuildId(buildId) {
        if (destroyed || !target) return;
        try {
            if (target[SPLIT_LOAD_GLOBAL] !== fn) return;
            publishedBuildId = buildId;
            publishedBuildIds.set(fn, buildId);
            target[BUILD_ID_GLOBAL] = buildId;
        } catch {
            // Ignore non-writable global objects.
        }
    }

    function maybePublishVerifiedBuildId() {
        if (destroyed) return;
        if (
            typeof mainBuildIdKnown === 'string'
            && /^[0-9a-f]{16}$/.test(mainBuildIdKnown)
            && manifestValue?.build_id === mainBuildIdKnown
        ) {
            mainBuildIdVerified = true;
            publishBuildId(mainBuildIdKnown);
        }
    }

    function bindMain(mainExports, bindOptions = {}) {
        const extraMainImports = bindOptions?.extraMainImports ?? options.extraMainImports;
        mainImportObj = buildMainImportObject(mainExports, extraMainImports);
        if (bindOptions?.mainModule) {
            mainModuleRef = bindOptions.mainModule;
            mainBuildIdKnown = readBuildIdFromModule(mainModuleRef);
            mainBuildIdVerified = false;
        } else if (bindOptions?.mainBytes) {
            mainBytesRef = bindOptions.mainBytes;
            mainBuildIdKnown = readBuildIdFromBytes(mainBytesRef);
            mainBuildIdVerified = false;
        } else if (bindOptions && 'mainBuildId' in bindOptions) {
            mainBuildIdKnown = bindOptions.mainBuildId || null;
            mainBuildIdVerified = false;
        }
        maybePublishVerifiedBuildId();
        resolveMainReady(mainImportObj);
        return mainImportObj;
    }

    /**
     * Fetches and compiles `main`'s `.wasm` once into a `WebAssembly.Module` so `index.html`
     * can pass it to `init({ module_or_path: mainModule })` and `bindMain(exports, { mainModule })`
     * without fetching or compiling `app_bg.wasm` twice.
     */
    async function compileMain(wasmUrl, compileOptions = {}) {
        if (typeof fetchImpl !== 'function') {
            throw new SplitLoadError('FETCH', 'No fetch implementation available to compile main wasm');
        }
        const timeoutMs = compileOptions.timeoutMs ?? defaultTimeoutMs;
        const deadline = trackDeadline(timeoutMs, `compiling main wasm ${wasmUrl}`);
        try {
            const response = await fetchWithDeadline(fetchImpl, wasmUrl, deadline);
            const bytes = await readResponseBytes(response, wasmUrl, deadline);
            const mod = await deadline.race(WebAssembly.compile(bytes));
            mainModuleRef = mod;
            mainBytesRef = bytes;
            mainBuildIdKnown = readBuildIdFromModule(mod) ?? readBuildIdFromBytes(bytes);
            mainBuildIdVerified = false;
            maybePublishVerifiedBuildId();
            return mod;
        } finally {
            deadline.clear();
        }
    }

    async function getManifest(deadlineOrOptions) {
        if (manifestValue) {
            maybePublishVerifiedBuildId();
            return manifestValue;
        }
        const isExternal = !deadlineOrOptions || typeof deadlineOrOptions.race !== 'function';
        const timeoutMs = isExternal
            ? (deadlineOrOptions?.timeoutMs ?? defaultTimeoutMs)
            : defaultTimeoutMs;
        const deadline = isExternal
            ? trackDeadline(timeoutMs, 'fetching split manifest')
            : deadlineOrOptions;
        try {
            if (!manifestPromise) {
                if (typeof fetchImpl !== 'function') {
                    throw new SplitLoadError('FETCH', 'No fetch implementation available to load split-manifest.json');
                }
                const manifestFile = options.manifestFile ?? 'split-manifest.json';
                const url = options.manifestUrl ?? resolveAssetUrl(manifestFile, options);
                manifestPromise = (async () => {
                    const res = await fetchWithDeadline(fetchImpl, url, deadline);
                    if (!res || !res.ok) {
                        const status = typeof res?.status === 'number' ? res.status : 0;
                        throw new SplitLoadError('FETCH', `HTTP ${status} fetching split manifest ${url}`, { status });
                    }
                    const parsed = await deadline.race(Promise.resolve().then(() => res.json()));
                    manifestValue = parsed;
                    maybePublishVerifiedBuildId();
                    return parsed;
                })().catch((err) => {
                    manifestPromise = null;
                    throw err;
                });
                manifestPromise.catch(() => {});
            }
            const resolved = await deadline.race(manifestPromise);
            maybePublishVerifiedBuildId();
            return resolved;
        } finally {
            if (isExternal) {
                deadline.clear();
            }
        }
    }

    async function resolveMainBuildId(manifest, deadline) {
        if (mainBuildIdKnown !== undefined) {
            return mainBuildIdKnown;
        }
        if (mainModuleRef) {
            mainBuildIdKnown = readBuildIdFromModule(mainModuleRef);
            return mainBuildIdKnown;
        }
        if (mainBytesRef) {
            mainBuildIdKnown = readBuildIdFromBytes(mainBytesRef);
            return mainBuildIdKnown;
        }
        const mainFile = manifest?.main?.file;
        if (mainFile && typeof fetchImpl === 'function') {
            if (!mainWasmFetchPromise) {
                const url = options.mainWasmUrl ?? resolveAssetUrl(mainFile, options);
                mainWasmFetchPromise = (async () => {
                    const res = await fetchWithDeadline(fetchImpl, url, deadline);
                    const bytes = await readResponseBytes(res, url, deadline);
                    mainBytesRef = bytes;
                    mainBuildIdKnown = readBuildIdFromBytes(bytes);
                    return mainBuildIdKnown;
                })().catch((err) => {
                    mainWasmFetchPromise = null;
                    throw err;
                });
            }
            return deadline.race(mainWasmFetchPromise);
        }
        return null;
    }

    async function verifyMainBuildId(manifest, deadline) {
        const expected = typeof manifest?.build_id === 'string' && /^[0-9a-f]{16}$/.test(manifest.build_id)
            ? manifest.build_id
            : null;
        if (!expected) {
            throw new SplitLoadError('STALE', 'Split manifest is missing a valid build_id', {
                expected: null,
                found: null,
            });
        }
        if (mainBuildIdVerified && mainBuildIdKnown === expected) {
            publishBuildId(expected);
            return expected;
        }
        const found = await resolveMainBuildId(manifest, deadline);
        if (!found || found !== expected) {
            throw new SplitLoadError(
                'STALE',
                found
                    ? `Main wasm rune_build_id mismatch: expected ${expected}, found ${found}`
                    : `Main wasm is missing required rune_build_id custom section (expected ${expected})`,
                { expected, found: found ?? null },
            );
        }
        mainBuildIdVerified = true;
        publishBuildId(expected);
        return expected;
    }

    async function verifyChunkBytes(entry, bytes, deadline) {
        if (typeof entry.raw_bytes === 'number' && entry.raw_bytes > 0 && bytes.byteLength !== entry.raw_bytes) {
            throw new SplitLoadError(
                'STALE',
                `Split chunk ${entry.name ?? entry.file} size mismatch: expected ${entry.raw_bytes} bytes, got ${bytes.byteLength}`,
                { expected: entry.raw_bytes, found: bytes.byteLength },
            );
        }
        if (typeof entry.sha256 === 'string' && entry.sha256) {
            const actual = await sha256Hex(bytes, deadline, cryptoObj);
            if (actual !== entry.sha256) {
                throw new SplitLoadError(
                    'STALE',
                    `Split chunk ${entry.name ?? entry.file} integrity mismatch: expected sha256 ${entry.sha256}, got ${actual}`,
                    { expected: entry.sha256, found: actual },
                );
            }
        }
        if (typeof options.verifyChunk === 'function') {
            await deadline.race(Promise.resolve().then(() => options.verifyChunk(entry, bytes)));
        }
    }

    function trackDeadline(timeoutMs, label) {
        const deadline = createDeadline(timeoutMs, label);
        activeDeadlines.add(deadline);
        const origClear = deadline.clear;
        deadline.clear = () => {
            activeDeadlines.delete(deadline);
            origClear();
        };
        return deadline;
    }

    function ensureActive(expectedEpoch, chunkName) {
        if (destroyed) {
            throw new SplitLoadError('FETCH', `Split loader was destroyed while loading chunk ${String(chunkName)}`);
        }
        if (epoch !== expectedEpoch) {
            throw new SplitLoadError('STALE', `Split loader was reset while loading chunk ${String(chunkName)}`);
        }
    }

    function compileChunk(manifest, entry, canonicalName, deadline, loadEpoch) {
        if (destroyed) {
            return Promise.reject(new SplitLoadError('FETCH', `Split loader was destroyed while loading chunk ${canonicalName}`));
        }
        if (epoch !== loadEpoch) {
            return Promise.reject(new SplitLoadError('STALE', `Split loader was reset while loading chunk ${canonicalName}`));
        }
        if (compiled.has(canonicalName)) {
            return Promise.resolve(compiled.get(canonicalName));
        }
        if (compiling.has(canonicalName)) {
            return deadline.race(compiling.get(canonicalName));
        }
        if (typeof fetchImpl !== 'function') {
            return Promise.reject(new SplitLoadError('FETCH', `No fetch implementation available to load chunk ${canonicalName}`));
        }
        const compileTask = (async () => {
            const url = resolveAssetUrl(entry.file, options);
            const response = await fetchWithDeadline(fetchImpl, url, deadline);
            if (response && (response.status === 404 || response.status === 410)) {
                throw new SplitLoadError(
                    'STALE',
                    `HTTP ${response.status} fetching content-addressed split chunk ${canonicalName} (${entry.file})`,
                    {
                        status: response.status,
                        expected: manifest.build_id ?? '',
                        found: `http-${response.status}`,
                    },
                );
            }
            const bytes = await readResponseBytes(response, url, deadline);
            await verifyChunkBytes(entry, bytes, deadline);
            ensureActive(loadEpoch, canonicalName);

            let wasmModule;
            try {
                wasmModule = await deadline.race(WebAssembly.compile(bytes));
            } catch (error) {
                if (deadline.isTimedOut()) throw deadline.error();
                if (error instanceof SplitLoadError) throw error;
                throw new SplitLoadError('COMPILE', `Failed compiling split chunk ${url}: ${error?.message ?? error}`, {
                    cause: error,
                });
            }

            // Untouched chunks stay byte-identical across unrelated edits (no global build_id
            // stamped inside them), so absence is valid; if a chunk explicitly embeds a
            // conflicting rune_build_id section, fail closed with STALE.
            const chunkBuildId = readBuildIdFromModule(wasmModule);
            if (chunkBuildId && manifest.build_id && chunkBuildId !== manifest.build_id) {
                throw new SplitLoadError(
                    'STALE',
                    `Split chunk ${canonicalName} build_id mismatch: expected ${manifest.build_id}, found ${chunkBuildId}`,
                    { expected: manifest.build_id, found: chunkBuildId },
                );
            }

            ensureActive(loadEpoch, canonicalName);
            compiled.set(canonicalName, wasmModule);
            return wasmModule;
        })();
        compileTask.catch(() => {});
        compiling.set(canonicalName, compileTask);
        return (async () => {
            try {
                return await deadline.race(compileTask);
            } finally {
                if (compiling.get(canonicalName) === compileTask) {
                    compiling.delete(canonicalName);
                }
            }
        })();
    }

    async function load(chunkName, loadOptions = {}) {
        const loadEpoch = epoch;
        const timeoutMs = loadOptions.timeoutMs ?? defaultTimeoutMs;
        const ownDeadline = !loadOptions._deadline;
        const deadline = loadOptions._deadline ?? trackDeadline(timeoutMs, `loading split chunk ${String(chunkName)}`);

        try {
            ensureActive(loadEpoch, chunkName);
            const manifest = manifestValue || await getManifest(deadline);
            ensureActive(loadEpoch, chunkName);
            const entry = findChunkEntry(manifest, chunkName);
            if (!entry) {
                throw new SplitLoadError('UNKNOWN_CHUNK', `Unknown split chunk: ${String(chunkName)}`);
            }
            const canonicalName = entry.name || chunkName;
            if (loaded.has(canonicalName)) {
                return loaded.get(canonicalName);
            }
            if (inflight.has(canonicalName)) {
                return await deadline.race(inflight.get(canonicalName));
            }

            const task = (async () => {
                const mainKnown = mainImportObj !== null
                    || mainBuildIdKnown !== undefined
                    || mainModuleRef !== null
                    || mainBytesRef !== null;
                if (mainKnown) {
                    await verifyMainBuildId(manifest, deadline);
                    ensureActive(loadEpoch, canonicalName);
                }

                const declaredShared = canonicalName !== 'shared'
                    && Array.isArray(entry.imports)
                    && entry.imports.includes('shared');
                let sharedTask = null;
                if (declaredShared) {
                    if (!manifest.shared) {
                        throw new SplitLoadError('COMPILE', `Split chunk ${canonicalName} requires shared chunk, but manifest.shared is null`);
                    }
                    sharedTask = load('shared', { timeoutMs });
                    sharedTask.catch(() => {});
                }

                const wasmModule = await compileChunk(manifest, entry, canonicalName, deadline, loadEpoch);

                const modImports = typeof WebAssembly.Module.imports === 'function'
                    ? WebAssembly.Module.imports(wasmModule)
                    : [];
                const needsShared = declaredShared || (
                    canonicalName !== 'shared'
                    && modImports.some((imp) => imp.module === SHARED_IMPORT_MODULE)
                );
                if (needsShared && !manifest.shared) {
                    throw new SplitLoadError('COMPILE', `Split chunk ${canonicalName} requires shared chunk, but manifest.shared is null`);
                }
                if (needsShared && !sharedTask) {
                    sharedTask = load('shared', { ...loadOptions, _deadline: deadline });
                    sharedTask.catch(() => {});
                }

                const mainNs = mainImportObj ?? await deadline.race(mainReady);
                ensureActive(loadEpoch, canonicalName);
                if (!mainNs) {
                    throw new SplitLoadError('FETCH', `Split loader was destroyed while loading chunk ${canonicalName}`);
                }
                await verifyMainBuildId(manifest, deadline);
                ensureActive(loadEpoch, canonicalName);

                const importObject = Object.create(null);
                if (options.extraImports && typeof options.extraImports === 'object') {
                    for (const key of Object.keys(options.extraImports)) {
                        importObject[key] = options.extraImports[key];
                    }
                }
                importObject[MAIN_IMPORT_MODULE] = mainNs;
                if (needsShared) {
                    const sharedLoaded = await deadline.race(sharedTask);
                    ensureActive(loadEpoch, canonicalName);
                    importObject[SHARED_IMPORT_MODULE] = sharedLoaded.exports;
                }

                let instance;
                try {
                    instance = await deadline.race(WebAssembly.instantiate(wasmModule, importObject));
                } catch (error) {
                    if (deadline.isTimedOut()) throw deadline.error();
                    if (error instanceof SplitLoadError) throw error;
                    throw new SplitLoadError(
                        'COMPILE',
                        `Failed instantiating split chunk ${canonicalName}: ${error?.message ?? error}`,
                        { cause: error },
                    );
                }
                ensureActive(loadEpoch, canonicalName);
                const result = { exports: instance.exports, buildId: manifest.build_id };
                loaded.set(canonicalName, result);
                return result;
            })();

            task.catch(() => {});
            inflight.set(canonicalName, task);
            try {
                return await deadline.race(task);
            } finally {
                if (inflight.get(canonicalName) === task) {
                    inflight.delete(canonicalName);
                }
            }
        } finally {
            if (ownDeadline) {
                deadline.clear();
            }
        }
    }

    function chunks() {
        const list = Array.isArray(manifestValue?.chunks) ? manifestValue.chunks : [];
        const names = [];
        const seen = new Set();
        for (const entry of list) {
            const name = typeof entry?.name === 'string' ? entry.name : '';
            if (name && !seen.has(name)) {
                seen.add(name);
                names.push(name);
            }
        }
        return names;
    }

    function resolveChunkName(chunkName) {
        if (typeof chunkName !== 'string' || !chunkName || !manifestValue) {
            return null;
        }
        const entry = findChunkEntry(manifestValue, chunkName);
        if (!entry) {
            return null;
        }
        return entry.name || chunkName;
    }

    function prefetch(chunkName, loadOptions = {}) {
        if (typeof chunkName !== 'string' || !chunkName) {
            return Promise.resolve(null);
        }
        if (manifestValue) {
            const canonicalName = resolveChunkName(chunkName);
            if (!canonicalName) {
                return Promise.resolve(null);
            }
            if (loaded.has(canonicalName)) {
                return Promise.resolve(loaded.get(canonicalName));
            }
            if (inflight.has(canonicalName)) {
                return inflight.get(canonicalName).catch(() => null);
            }
            return load(canonicalName, loadOptions).catch(() => null);
        }
        return load(chunkName, loadOptions).catch(() => null);
    }

    function reset() {
        epoch += 1;
        loaded.clear();
        inflight.clear();
        compiled.clear();
        compiling.clear();
        mainBuildIdVerified = false;
    }

    const fn = (chunkName, loadOptions) => load(chunkName, loadOptions);
    const prefetchFn = (chunkName, loadOptions) => prefetch(chunkName, loadOptions);
    const chunksFn = () => chunks();
    if (target) {
        try {
            const prev = target[SPLIT_LOAD_GLOBAL];
            target[SPLIT_LOAD_GLOBAL] = fn;
            if (target[SPLIT_LOAD_GLOBAL] === fn && prev !== fn && typeof prev === 'function') {
                const prevId = publishedBuildIds.get(prev);
                if (prevId !== undefined && target[BUILD_ID_GLOBAL] === prevId) {
                    delete target[BUILD_ID_GLOBAL];
                }
                publishedBuildIds.delete(prev);
            }
            target[SPLIT_PREFETCH_GLOBAL] = prefetchFn;
            target[SPLIT_CHUNKS_GLOBAL] = chunksFn;
        } catch {
            // Ignore non-writable global objects.
        }
    }

    function destroy() {
        destroyed = true;
        reset();
        const destroyError = new SplitLoadError('FETCH', 'Split loader was destroyed');
        for (const deadline of [...activeDeadlines]) {
            deadline.cancel(destroyError);
            deadline.clear();
        }
        if (mainImportObj === null) {
            resolveMainReady(null);
        }
        if (target) {
            try {
                const isActive = target[SPLIT_LOAD_GLOBAL] === fn;
                if (isActive) {
                    delete target[SPLIT_LOAD_GLOBAL];
                }
                if (target[SPLIT_PREFETCH_GLOBAL] === prefetchFn) {
                    delete target[SPLIT_PREFETCH_GLOBAL];
                }
                if (target[SPLIT_CHUNKS_GLOBAL] === chunksFn) {
                    delete target[SPLIT_CHUNKS_GLOBAL];
                }
                if (isActive && publishedBuildId !== null && target[BUILD_ID_GLOBAL] === publishedBuildId) {
                    delete target[BUILD_ID_GLOBAL];
                }
            } catch {
                // Ignore non-writable global objects.
            }
        }
        publishedBuildIds.delete(fn);
        publishedBuildId = null;
    }

    if (Array.isArray(options.prefetchChunks)) {
        for (const name of new Set(options.prefetchChunks)) {
            prefetch(name);
        }
    }

    return {
        load,
        prefetch,
        chunks,
        resolveChunkName,
        bindMain,
        compileMain,
        getManifest,
        reset,
        destroy,
    };
}

/**
 * Convenience helper that creates the split loader, installs `window.__runeSplitLoad`,
 * and immediately binds `main`'s exports.
 */
export function installSplitLoader(mainExports, options = {}) {
    const loader = createSplitLoader(options);
    loader.bindMain(mainExports, options);
    return loader;
}