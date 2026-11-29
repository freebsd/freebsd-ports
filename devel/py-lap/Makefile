PORTNAME=	lap
PORTVERSION=	0.5.14
CATEGORIES=	devel python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	rodrigo@FreeBSD.org
COMMENT=	Linear Assignment Problem Solver
WWW=		https://github.com/gatagat/lap

LICENSE=	BSD-2-Clause
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}numpy>0:math/py-numpy@${PY_FLAVOR}

USES=		python
USE_PYTHON=	autoplist cython distutils optsuffix

.include <bsd.port.mk>
