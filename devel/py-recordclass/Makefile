PORTNAME=	recordclass
PORTVERSION=	0.24.1
CATEGORIES=	devel python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	thierry@FreeBSD.org
COMMENT=	Mutable variants of tuple and collections.namedtuple
WWW=		https://github.com/intellimath/recordclass

LICENSE=	MIT
LICENSE_FILES=	${WRKSRC}/LICENSE.txt

BUILD_DEPENDS=	${PY_SETUPTOOLS} \
		${PYTHON_PKGNAMEPREFIX}wheel>0:devel/py-wheel@${PY_FLAVOR}

USES=		python
USE_PYTHON=	autoplist cython pep517

PLIST_SUB=	VER=${PORTVERSION}

.if ! defined(WITH_DEBUG)
LDFLAGS+=	-s
.endif

do-test: install
	(cd ${WRKSRC} &&	\
	${PYTHON_CMD} -c "from recordclass.test import *; test_all()")

.include <bsd.port.mk>
