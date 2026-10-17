PORTNAME=	pydub
DISTVERSIONPREFIX=	v
DISTVERSION=	0.25.1
PORTREVISION=	4
CATEGORIES=	audio python
#MASTER_SITES=	PYPI # no tests
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Manipulate audio with an simple and easy high level interface
WWW=		http://pydub.com/

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}setuptools>=0:devel/py-setuptools@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}wheel>=0:devel/py-wheel@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}pyaudio>0:audio/py-pyaudio@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}scipy>0:science/py-scipy@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}simpleaudio>0:audio/py-simpleaudio@${PY_FLAVOR} \
		ffmpeg:multimedia/ffmpeg

USES=		python

USE_GITHUB=	yes
GH_ACCOUNT=	jiaaro
USE_PYTHON=	autoplist concurrent pep517 pytest # tests fail to run, see https://github.com/jiaaro/pydub/issues/712
TEST_ENV=	${MAKE_ENV} \
		PYTHONPATH=${STAGEDIR}${PYTHONPREFIX_SITELIBDIR}

NO_ARCH=	yes

TEST_WRKSRC=	${WRKSRC}/test

.include <bsd.port.pre.mk>

# audioop was removed from the standard library in Python 3.13
.if ${PYTHON_REL} >= 31300
RUN_DEPENDS+=	${PYTHON_PKGNAMEPREFIX}audioop-lts>=0:audio/py-audioop-lts@${PY_FLAVOR}
.endif

.include <bsd.port.post.mk>
