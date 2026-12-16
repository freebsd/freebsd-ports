PORTNAME=	glcontext
DISTVERSION=	3.2.0
CATEGORIES=	graphics
#MASTER_SITES=	PYPI # no tests
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Portable OpenGL context for Python
WWW=		https://github.com/moderngl/glcontext

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PY_SETUPTOOLS} \
		${PYTHON_PKGNAMEPREFIX}wheel>0:devel/py-wheel@${PY_FLAVOR}

USES=		display:test localbase python xorg
USE_PYTHON=	pep517 autoplist
USE_XORG=	x11

USE_GITHUB=	yes
GH_ACCOUNT=	moderngl

post-install:
	@${STRIP_CMD} \
		${STAGEDIR}${PYTHON_SITELIBDIR}/glcontext/x11${PYTHON_TAG}.so \
		${STAGEDIR}${PYTHON_SITELIBDIR}/glcontext/egl${PYTHON_TAG}.so

# upstream tests are only a conftest for the moderngl test-suite
do-test:
	@cd ${WRKDIR} && ${SETENV} ${MAKE_ENV} PYTHONPATH=${STAGEDIR}${PYTHONPREFIX_SITELIBDIR} \
		${PYTHON_CMD} -c "import glcontext; b = glcontext.default_backend()(mode='standalone', glversion=330); print(b.load('glGetString'))"

# tests as of 3.2.0: smoke test only (creates a standalone X11 GL context)

.include <bsd.port.mk>
