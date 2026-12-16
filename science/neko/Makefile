PORTNAME=	neko
DISTVERSION=	1.1.2
PORTREVISION=	1
CATEGORIES=	science
MASTER_SITES=	https://github.com/ExtremeFLOW/neko/releases/download/v${DISTVERSION}/

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Framework for high-order spectral element flow simulations
WWW=		https://neko.cfd/ \
		https://github.com/ExtremeFLOW/neko

LICENSE=	BSD3CLAUSE
LICENSE_FILE=	${WRKSRC}/COPYING

BROKEN_i386=	fails to compile: Type mismatch in argument 's' at (1); passed INTEGER(8) to INTEGER(4)

LIB_DEPENDS=	libjsonfortran.so:devel/json-fortran \
		libopenblas.so:math/openblas
TEST_DEPENDS=	bash:shells/bash \
		${PYTHON_PKGNAMEPREFIX}pytest>=0:devel/py-pytest@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}numpy>=0:math/py-numpy@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}json5>=0:devel/py-json5@${PY_FLAVOR}

USES=		fortran gmake libtool mpi:mpich pkgconfig python:build,test shebangfix

SHEBANG_GLOB=	*.sh

GNU_CONFIGURE=	yes

BINARY_ALIAS=	python=${PYTHON_CMD}

post-extract:
	@${MV} ${WRKSRC}/src/math/math.f90 ${WRKSRC}/src/math/math.F90
	@${MV} ${WRKSRC}/src/math/fdm.f90 ${WRKSRC}/src/math/fdm.F90

post-patch:
	@${REINPLACE_CMD} -e 's|math/math\.f90|math/math.F90|' \
		-e 's|math/fdm\.f90|math/fdm.F90|' ${WRKSRC}/src/Makefile.in

do-test:
	@${MKDIR} ${WRKSRC}/contrib/neko_log_parser
	@${CP} ${FILESDIR}/neko_log_parser.py ${WRKSRC}/contrib/neko_log_parser/
	@${CHMOD} +x ${WRKSRC}/makeneko
	@${REINPLACE_CMD} -e 's|^prefix=.*|prefix=${WRKSRC}|' \
		-e 's|^includedir_pkg=.*|includedir_pkg=${WRKSRC}/src|' \
		-e 's|^libdir=.*|libdir=${WRKSRC}/src/.libs|' \
		${WRKSRC}/makeneko ${WRKSRC}/neko.pc
	@cd ${WRKSRC}/tests/integration && ${SETENV} ${TEST_ENV} \
		PKG_CONFIG_PATH=${WRKSRC} \
		NEKO_EXEC=${WRKSRC}/src/neko \
		MAKENEKO_EXEC=${WRKSRC}/makeneko \
		PYTHONNOUSERSITE=1 \
		${PYTHON_CMD} -m pytest -p no:xdist -p no:parallel \
		--launcher-script=${WRKSRC}/tests/integration/default_cpu_launcher.sh \
		tests

# tests as of 1.1.2: 14 passed in 135.32s

.include <bsd.port.mk>
