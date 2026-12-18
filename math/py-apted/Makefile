PORTNAME=	apted
PORTVERSION=	1.1.0
CATEGORIES=	math python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	APTED algorithm for the Tree Edit Distance
WWW=		https://github.com/JoaoFelipe/apted

LICENSE=	MIT

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}setuptools>0:devel/py-setuptools@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}setuptools-scm>=8.3.1:devel/py-setuptools-scm@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}wheel>0:devel/py-wheel@${PY_FLAVOR}

USES=		python
USE_PYTHON=	autoplist concurrent pep517

NO_ARCH=	yes

# setuptools in the tree does not support SPDX license strings and is older than required
post-patch:
	@${REINPLACE_CMD} -e '/^license = /d' -e 's/"setuptools>=[0-9.]*"/"setuptools"/' ${WRKSRC}/pyproject.toml

.include <bsd.port.mk>
