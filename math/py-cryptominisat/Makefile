PORTNAME=	cryptominisat
DISTVERSION=	5.11.21
PORTREVISION=	1
CATEGORIES=	math python
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	arrowd@FreeBSD.org
COMMENT=	Bindings to CryptoMiniSat (a SAT solver)
WWW=		https://github.com/msoos/cryptominisat

LICENSE=	MIT LGPL-2.1-only
LICENSE_COMB=	multi
LICENSE_FILE_MIT=		${WRKSRC}/LICENSE.txt
LICENSE_FILE_LGPL-2.1-only=	${WRKSRC}/LICENSE.txt

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}toml>0:textproc/py-toml@${PY_FLAVOR}
LIB_DEPENDS=	libcryptominisat5.so:math/cryptominisat
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}toml>0:textproc/py-toml@${PY_FLAVOR}

USES=		compiler:c++11-lib python
USE_PYTHON=	autoplist distutils
USE_GITHUB=	yes

GH_ACCOUNT=	msoos

post-install:
	${STRIP_CMD} ${STAGEDIR}${PYTHONPREFIX_SITELIBDIR}/pycryptosat*.so

.include <bsd.port.mk>
