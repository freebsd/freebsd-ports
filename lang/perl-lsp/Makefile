PORTNAME=	perl-lsp
DISTVERSIONPREFIX=	v
DISTVERSION=	0.11.2
CATEGORIES=	lang

MAINTAINER=	adamw@FreeBSD.org
COMMENT=	Perl language server with deep semantic intelligence
WWW=		https://crates.io/crates/perl-lsp

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

LIB_DEPENDS=	libzstd.so:archivers/zstd
TEST_DEPENDS=	cargo-nextest:devel/nextest

USES=		cargo
USE_GITHUB=	yes
GH_ACCOUNT=	tree-sitter-perl

PLIST_FILES=	bin/perl-lsp

do-test:
	${CARGO_CARGO_RUN} nextest run \
		${CARGO_TEST_ARGS} ${CARGO_TEST_AFTER_ARGS}

.include <bsd.port.mk>
