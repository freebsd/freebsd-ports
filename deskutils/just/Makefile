PORTNAME=	just
DISTVERSION=	1.60.0
CATEGORIES=	deskutils

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Just a command runner: handy way to save/run project-specific commands
WWW=		https://just.systems/ \
		https://github.com/casey/just

LICENSE=	CC0-1.0
LICENSE_FILE=	${WRKSRC}/LICENSE

BROKEN_armv7=	compilation fails: error[E0308]: mismatched types, see https://github.com/dotenv-rs/dotenv/issues/83

USES=		cargo
USE_GITHUB=	yes
GH_ACCOUNT=	casey

CARGO_CRATES=	aho-corasick-1.1.5 \
		android_system_properties-0.1.7 \
		anstream-1.0.1 \
		anstyle-1.0.15 \
		anstyle-parse-1.0.1 \
		anstyle-query-1.1.6 \
		anstyle-wincon-3.0.12 \
		arrayvec-0.7.9 \
		autocfg-1.5.2 \
		bitflags-2.13.2 \
		blake3-1.8.9 \
		block-buffer-0.12.3 \
		block2-0.6.2 \
		bstr-1.14.0 \
		bumpalo-3.20.4 \
		bytecount-0.6.9 \
		camino-1.2.6 \
		cc-1.15.0 \
		cfg-if-1.0.5 \
		cfg_aliases-0.2.2 \
		chacha20-0.10.2 \
		chrono-0.4.46 \
		clap-4.6.10 \
		clap_builder-4.6.10 \
		clap_complete-4.6.12 \
		clap_derive-4.6.9 \
		clap_lex-1.1.2 \
		clap_mangen-0.3.4 \
		colorchoice-1.0.6 \
		const-oid-0.10.3 \
		constant_time_eq-0.6.2 \
		core-foundation-sys-0.8.7 \
		cpufeatures-0.3.2 \
		crossbeam-deque-0.8.8 \
		crossbeam-epoch-0.9.21 \
		crossbeam-utils-0.8.23 \
		crypto-common-0.2.2 \
		ctrlc-3.5.4 \
		diff-0.1.13 \
		digest-0.11.3 \
		digest-io-0.1.0 \
		dirs-6.0.0 \
		dirs-7.0.0 \
		dirs-sys-0.5.0 \
		dispatch2-0.3.1 \
		equivalent-1.0.3 \
		errno-0.3.15 \
		fastrand-2.5.0 \
		find-msvc-tools-0.1.18 \
		fnv-1.0.7 \
		futures-core-0.3.34 \
		futures-task-0.3.34 \
		futures-util-0.3.34 \
		getopts-0.2.24 \
		getrandom-0.4.4 \
		hashbrown-0.17.2 \
		heck-0.5.0 \
		hermit-abi-0.5.3 \
		hex-0.4.3 \
		hybrid-array-0.4.16 \
		iana-time-zone-0.1.65 \
		iana-time-zone-haiku-0.1.2 \
		indexmap-2.15.0 \
		is_executable-1.0.6 \
		is_terminal_polyfill-1.70.2 \
		itoa-1.0.19 \
		js-sys-0.3.107 \
		libc-0.2.192 \
		libredox-0.1.25 \
		linux-raw-sys-0.12.1 \
		log-0.4.35 \
		memchr-2.8.4 \
		memmap2-0.9.12 \
		nix-0.32.0 \
		nu-ansi-term-0.50.3 \
		num-traits-0.2.19 \
		num_cpus-1.17.0 \
		objc2-0.6.5 \
		objc2-encode-4.1.0 \
		once_cell-1.21.4 \
		once_cell_polyfill-1.70.2 \
		option-ext-0.2.0 \
		papergrid-0.18.0 \
		percent-encoding-2.3.2 \
		pin-project-lite-0.2.19 \
		pretty_assertions-1.4.1 \
		proc-macro2-1.0.107 \
		pulldown-cmark-0.9.6 \
		pulldown-cmark-0.13.6 \
		pulldown-cmark-to-cmark-10.0.4 \
		quote-1.0.47 \
		r-efi-7.2.0 \
		rand-0.10.5 \
		rand_core-0.10.1 \
		rayon-core-1.13.0 \
		redox_users-0.5.3 \
		regex-1.13.2 \
		regex-automata-0.4.19 \
		regex-syntax-0.8.12 \
		roff-1.1.1 \
		rustix-1.1.6 \
		rustversion-1.0.23 \
		ryu-1.0.23 \
		semver-1.0.28 \
		serde-1.0.230 \
		serde_core-1.0.230 \
		serde_derive-1.0.230 \
		serde_json-1.0.157 \
		serde_yaml-0.9.34+deprecated \
		sha2-0.11.3 \
		shellexpand-3.1.2 \
		shlex-2.0.1 \
		similar-3.3.0 \
		slab-0.4.12 \
		snafu-0.9.2 \
		snafu-derive-0.9.2 \
		strsim-0.11.1 \
		strum-0.28.0 \
		strum_macros-0.28.0 \
		syn-2.0.119 \
		syn-3.0.10 \
		tabled-0.22.0 \
		tabled_derive-0.12.0 \
		tempfile-3.27.0 \
		terminal_size-0.4.4 \
		testing_table-0.3.0 \
		thiserror-2.0.21 \
		thiserror-impl-2.0.21 \
		typed-arena-2.0.2 \
		typenum-1.20.1 \
		unicase-2.10.0 \
		unicode-ident-1.0.27 \
		unicode-segmentation-1.14.0 \
		unicode-width-0.2.3 \
		unsafe-libyaml-0.2.11 \
		utf8parse-0.2.2 \
		uuid-1.29.3 \
		wasm-bindgen-0.2.130 \
		wasm-bindgen-macro-0.2.130 \
		wasm-bindgen-macro-support-0.2.130 \
		wasm-bindgen-shared-0.2.130 \
		which-8.0.7 \
		windows-core-0.62.2 \
		windows-implement-0.60.2 \
		windows-interface-0.59.3 \
		windows-link-0.2.1 \
		windows-link-0.101.0 \
		windows-result-0.4.1 \
		windows-strings-0.5.1 \
		windows-sys-0.61.2 \
		windows-sys-0.101.0 \
		yansi-1.0.1 \
		zmij-1.0.23
PLIST_FILES=	bin/${PORTNAME}

OPTIONS_DEFINE=		COMPLETIONS
OPTIONS_DEFAULT=	COMPLETIONS

COMPLETIONS_DESC=		Build and install bash, fish and zsh shell completions
COMPLETIONS_PLIST_FILES=	share/bash-completion/completions/${PORTNAME} \
				share/fish/vendor_completions.d/${PORTNAME}.fish \
				share/zsh/site-functions/_${PORTNAME}

post-install-COMPLETIONS-on:
.for _shell in bash fish zsh
	${STAGEDIR}${PREFIX}/bin/${PORTNAME} --completions ${_shell} \
		>${STAGEDIR}${PREFIX}/${COMPLETIONS_PLIST_FILES:M*${_shell}*}
.endfor

.include <bsd.port.mk>
