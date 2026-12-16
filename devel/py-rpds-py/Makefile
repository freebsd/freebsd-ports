PORTNAME=	rpds-py
PORTVERSION=	2026.11.1
DISTVERSIONPREFIX=	v
PORTREVISION=	1
CATEGORIES=	devel python
#MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}
#DISTFILES=	rpds_py-${PORTVERSION}${EXTRACT_SUFX}

MAINTAINER=	sunpoet@FreeBSD.org
COMMENT=	Python bindings to Rust persistent data structures (rpds)
WWW=		https://rpds.readthedocs.io/en/latest/ \
		https://github.com/crate-py/rpds

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}maturin>=1.9<2.0:devel/py-maturin@${PY_FLAVOR}

USES=		cargo python
USE_PYTHON=	autoplist concurrent pep517

CARGO_BUILD=	no
CARGO_INSTALL=	no
CARGO_TEST=	no
#WRKSRC=		${WRKDIR}/rpds_py-${PORTVERSION}

USE_GITHUB=	yes
GH_ACCOUNT=	crate-py
GH_PROJECT=	rpds

.include <bsd.port.mk>
