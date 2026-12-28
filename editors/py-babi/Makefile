PORTNAME=	babi
DISTVERSION=	1.8.0
CATEGORIES=	editors python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	laxul@pm.me
COMMENT=	Text Editor written in Python
WWW=		https://github.com/asottile/babi

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_RUN_DEPENDS=${PYTHON_PKGNAMEPREFIX}babi-grammars>=0:devel/py-babi-grammars@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}identify>=0:devel/py-identify@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}onigurumacffi>=0.0.18:devel/py-onigurumacffi@${PY_FLAVOR}
BUILD_DEPENDS+=	${PYTHON_PKGNAMEPREFIX}setuptools>=0:devel/py-setuptools@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}wheel>=0:devel/py-wheel@${PY_FLAVOR}

USES=		python
USE_PYTHON=	autoplist pep517

NO_ARCH=	yes

.include <bsd.port.mk>
