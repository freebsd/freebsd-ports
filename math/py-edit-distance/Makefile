PORTNAME=	edit-distance
PORTVERSION=	2.0.0
CATEGORIES=	math python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}
DISTNAME=	edit_distance-${PORTVERSION}

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Computing edit distance on arbitrary Python sequences
WWW=		https://github.com/belambert/edit-distance

LICENSE=	APACHE20

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}hatchling>0:devel/py-hatchling@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}hatch-vcs>0:devel/py-hatch-vcs@${PY_FLAVOR}

USES=		python
USE_PYTHON=	autoplist concurrent pep517 pytest
NO_ARCH=	yes

# tests as of 2.0.0: 24 passed in 1.58s

.include <bsd.port.mk>
