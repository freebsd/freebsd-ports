PORTNAME=	yara-x
PORTVERSION=	1.25.0
CATEGORIES=	security python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}
DISTFILES=	${DISTNAME:C/-/_/}${EXTRACT_SUFX}

MAINTAINER=	thierry@FreeBSD.org
COMMENT=	Python bindings for YARA-X
WWW=		https://virustotal.github.io/yara-x

LICENSE=	BSD-3-Clause

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}maturin>=0:devel/py-maturin@${PY_FLAVOR}

USES=		cargo python
USE_PYTHON=	pep517

CARGO_BUILD=	no
CARGO_INSTALL=	no
CARGO_TEST=	no

WRKSRC=		${WRKDIR}/${DISTNAME:C/-/_/}
PLIST_SUB=	VER=${PORTVERSION}

.include <bsd.port.mk>
