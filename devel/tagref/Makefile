PORTNAME=	tagref
DISTVERSIONPREFIX=	v
DISTVERSION=	1.14.1
PORTREVISION=	0
CATEGORIES=	devel

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Tagref helps you maintain cross-references in your code
WWW=		https://github.com/stepchowfun/tagref

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE.md

USES=		cargo

USE_GITHUB=	yes
GH_ACCOUNT=	stepchowfun

CARGO_CRATES=	aho-corasick-1.1.5 \
		anstream-1.0.1 \
		anstyle-1.0.15 \
		anstyle-parse-1.0.1 \
		anstyle-query-1.1.6 \
		anstyle-wincon-3.0.12 \
		bitflags-2.13.2 \
		bstr-1.14.0 \
		clap-4.6.10 \
		clap_builder-4.6.10 \
		clap_derive-4.6.9 \
		clap_lex-1.1.2 \
		colorchoice-1.0.6 \
		colored-3.1.1 \
		crossbeam-deque-0.8.8 \
		crossbeam-epoch-0.9.21 \
		crossbeam-utils-0.8.23 \
		equivalent-1.0.3 \
		errno-0.3.15 \
		globset-0.4.22 \
		hashbrown-0.17.2 \
		heck-0.5.0 \
		ignore-0.4.35 \
		indexmap-2.15.0 \
		is_terminal_polyfill-1.70.2 \
		itoa-1.0.19 \
		libc-0.2.191 \
		libyaml-rs-0.3.0 \
		linux-raw-sys-0.12.1 \
		log-0.4.35 \
		memchr-2.8.4 \
		once_cell_polyfill-1.70.2 \
		proc-macro2-1.0.107 \
		quote-1.0.47 \
		regex-1.13.2 \
		regex-automata-0.4.19 \
		regex-syntax-0.8.12 \
		rustix-1.1.6 \
		ryu-1.0.23 \
		same-file-1.0.6 \
		serde-1.0.230 \
		serde_core-1.0.230 \
		serde_derive-1.0.230 \
		strsim-0.11.1 \
		syn-3.0.10 \
		terminal_size-0.4.4 \
		unicode-ident-1.0.27 \
		utf8parse-0.2.2 \
		walkdir-2.5.1 \
		winapi-util-0.1.11 \
		windows-link-0.2.1 \
		windows-link-0.101.0 \
		windows-sys-0.61.2 \
		windows-sys-0.101.0 \
		yaml_serde-0.10.7

PLIST_FILES=	bin/${PORTNAME}

.include <bsd.port.mk>
