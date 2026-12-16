PORTNAME=	pycodestyle
PORTVERSION=	2.15.0
CATEGORIES=	devel python
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	ports@FreeBSD.org
COMMENT=	Python style guide checker
WWW=		https://pycodestyle.readthedocs.io/en/latest/ \
		https://pypi.org/project/pycodestyle/ \
		https://github.com/PyCQA/pycodestyle

LICENSE=	MIT # mentioned as "Expat"

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}setuptools>0:devel/py-setuptools@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}wheel>0:devel/py-wheel@${PY_FLAVOR}

USES=		python
USE_GITHUB=	yes
GH_ACCOUNT=	PyCQA
USE_PYTHON=	autoplist concurrent pep517 pytest
NO_ARCH=	yes

.include <bsd.port.mk>
