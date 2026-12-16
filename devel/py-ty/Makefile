PORTNAME=	ty
DISTVERSION=	1.4.0
PORTREVISION=	1
CATEGORIES=	devel python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}
DISTFILES=	${DISTNAME}${EXTRACT_SUFX}

MAINTAINER=	tagattie@FreeBSD.org
COMMENT=	Extremely fast Python type checker, written in Rust
WWW=		https://github.com/astral-sh/ty

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

BROKEN_i386=	fails to build: rustc-LLVM ERROR: out of memory

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}maturin>=1.0<2.0:devel/py-maturin@${PY_FLAVOR}
LIB_DEPENDS=	libzstd.so:archivers/zstd

USES=		cargo gmake python

USE_PYTHON=	autoplist concurrent pep517

CARGO_CARGOTOML=${WRKSRC}/ruff/Cargo.toml
CARGO_CARGOLOCK=${WRKSRC}/ruff/Cargo.lock
CARGO_BUILD=	no
CARGO_INSTALL=	no
CARGO_TEST_ARGS=--no-fail-fast

MAKE_ENV=	${CARGO_ENV}

PORTDOCS=	README.md

OPTIONS_DEFINE=	DOCS

post-install-DOCS-on:
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
	${INSTALL_MAN} ${PORTDOCS:S|^|${WRKSRC}/|} ${STAGEDIR}${DOCSDIR}

.include <bsd.port.mk>
