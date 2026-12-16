PORTNAME=	fissix
PORTVERSION=	26.10.29
CATEGORIES=	devel python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	sunpoet@FreeBSD.org
COMMENT=	Monkeypatches to override default behavior of lib2to3
WWW=		https://github.com/amyreese/fissix

LICENSE=	PSF-2.0
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}flit-core>=3.12.0<5:devel/py-flit-core@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}platformdirs>=4.4.0:devel/py-platformdirs@${PY_FLAVOR}

USES=		python shebangfix
USE_PYTHON=	autoplist concurrent pep517

NO_ARCH=	yes
PEP517_BUILD_CMD=	${PYTHON_CMD} -m build --no-isolation ${PEP517_BUILD_CONFIG_SETTING}

SHEBANG_FILES=	fissix/pgen2/token.py

.include <bsd.port.mk>
