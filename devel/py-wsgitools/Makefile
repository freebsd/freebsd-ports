PORTNAME=	wsgitools
PORTVERSION=	0.3.1
PORTREVISION=	2
CATEGORIES=	devel python
MASTER_SITES=	http://subdivi.de/~helmut/${PORTNAME}/dist/
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}
DISTFILES=	${DISTNAME}${EXTRACT_SUFX} \
		${DISTNAME}${EXTRACT_SUFX}.asc
EXTRACT_ONLY=	${DISTNAME}${EXTRACT_SUFX}

MAINTAINER=	ports@FreeBSD.org
COMMENT=	Useful middlewares and filters for wsgi as well as scgi servers
WWW=		https://subdivi.de/~helmut/wsgitools/

LICENSE=	GPLv2+

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}setuptools>=0:devel/py-setuptools@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}wheel>=0:devel/py-wheel@${PY_FLAVOR}
TEST_DEPENDS=	${PYTHON_PKGNAMEPREFIX}sqlite3>=0:databases/py-sqlite3@${PY_FLAVOR}

USES=		python
USE_PYTHON=	autoplist concurrent pep517

do-test:
	cd ${WRKSRC} && ${SETENVI} ${WRK_ENV} ${TEST_ENV} ${PYTHON_CMD} ./test.py

.include <bsd.port.pre.mk>

.if ${PYTHON_REL} >= 31300
RUN_DEPENDS+=	${PYTHON_PKGNAMEPREFIX}legacy-cgi>=0:www/py-legacy-cgi@${PY_FLAVOR}
.endif

.if ${PYTHON_REL} >= 31200
# asyncore was removed in Python 3.12; drop the asyncore-based SCGI server
post-patch:
	@${RM} ${WRKSRC}/wsgitools/scgi/asynchronous.py
.endif

.include <bsd.port.post.mk>
