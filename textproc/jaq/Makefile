PORTNAME=	jaq
DISTVERSIONPREFIX=	v
DISTVERSION=	3.3.0
PORTREVISION=	0
CATEGORIES=	textproc

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	jq clone focused on correctness, speed, and simplicity
WWW=		https://github.com/01mf02/jaq

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE-MIT

BROKEN_i386=	compilation fails: undefined symbol: __atomic_load_8

USES=		cargo
USE_GITHUB=	yes
GH_ACCOUNT=	01mf02

CARGO_BUILD_ARGS=	--package=jaq
CARGO_INSTALL_PATH=	jaq
CARGO_CRATES=	aho-corasick-1.1.5 \
		arbitrary-1.5.0 \
		arraydeque-0.5.1 \
		autocfg-1.5.1 \
		base64-0.22.1 \
		bitflags-2.13.2 \
		bstr-1.14.0 \
		bumpalo-3.14.0 \
		bytes-1.12.2 \
		cc-1.12.0 \
		cfg-if-1.0.5 \
		cfg_aliases-0.2.2 \
		ciborium-io-0.2.2 \
		ciborium-ll-0.2.2 \
		clipboard-win-5.4.3 \
		codesnake-0.3.1 \
		console_log-1.1.0 \
		crunchy-0.2.4 \
		dirs-7.0.0 \
		dirs-sys-0.5.0 \
		dyn-clone-1.0.20 \
		env_logger-0.10.2 \
		equivalent-1.0.3 \
		errno-0.3.15 \
		error-code-3.4.0 \
		fastrand-2.5.0 \
		find-msvc-tools-0.1.16 \
		foldhash-0.1.5 \
		getrandom-0.3.3 \
		half-2.4.1 \
		hashbrown-0.15.5 \
		hifijson-0.5.1 \
		indexmap-2.10.0 \
		itoa-1.0.19 \
		jiff-0.2.46 \
		jiff-core-0.1.8 \
		jiff-static-0.2.46 \
		jiff-tzdb-0.1.10 \
		jiff-tzdb-platform-0.1.3 \
		js-sys-0.3.82 \
		libc-0.2.191 \
		libm-0.2.16 \
		libmimalloc-sys-0.1.49 \
		libredox-0.1.25 \
		linux-raw-sys-0.12.1 \
		log-0.4.29 \
		memchr-2.8.3 \
		memmap2-0.9.12 \
		mimalloc-0.1.52 \
		nix-0.31.4 \
		num-bigint-0.4.8 \
		num-integer-0.1.47 \
		num-traits-0.2.19 \
		once_cell-1.21.4 \
		option-ext-0.2.0 \
		portable-atomic-1.15.0 \
		portable-atomic-util-0.2.8 \
		proc-macro2-1.0.106 \
		quote-1.0.41 \
		r-efi-5.3.0 \
		redox_users-0.5.3 \
		regex-automata-0.4.19 \
		regex-bites-0.1.6 \
		rustix-1.1.6 \
		rustversion-1.0.23 \
		rustyline-18.0.1 \
		ryu-1.0.20 \
		saphyr-parser-0.4.1 \
		self_cell-1.3.0 \
		serde-1.0.228 \
		serde_core-1.0.228 \
		serde_derive-1.0.228 \
		serde_json-1.0.149 \
		shlex-2.0.1 \
		smallvec-1.16.6 \
		syn-2.0.108 \
		syn-3.0.10 \
		tempfile-3.27.0 \
		thiserror-2.0.24 \
		thiserror-impl-2.0.24 \
		toml-span-0.7.2 \
		typed-arena-2.0.2 \
		unicode-ident-1.0.18 \
		unicode-segmentation-1.13.3 \
		unicode-width-0.1.14 \
		unicode-width-0.2.3 \
		urlencoding-2.1.3 \
		utf8parse-0.2.2 \
		wasi-0.14.2+wasi-0.2.4 \
		wasm-bindgen-0.2.105 \
		wasm-bindgen-macro-0.2.105 \
		wasm-bindgen-macro-support-0.2.105 \
		wasm-bindgen-shared-0.2.105 \
		web-sys-0.3.82 \
		windows-link-0.2.1 \
		windows-sys-0.61.2 \
		wit-bindgen-rt-0.39.0 \
		xmlparser-0.13.6 \
		zmij-1.0.23

PLIST_FILES=	bin/${PORTNAME}

.include <bsd.port.options.mk>

.if ${ARCH} == powerpc
LIB_DEPENDS+=	libatomic.so:lang/gcc${GCC_DEFAULT}
LDFLAGS+=	-L/usr/local/lib/gcc${GCC_DEFAULT} -latomic
.endif

.include <bsd.port.mk>
