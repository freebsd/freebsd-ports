PORTNAME=	scs
DISTVERSION=	3.4.0
CATEGORIES=	math

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Solver of convex cone problems via operator splitting
WWW=		https://github.com/cvxgrp/scs

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE.txt

USES=		gmake blaslapack:openblas fortran # fortran is for openblas
USE_LDCONFIG=	yes

USE_GITHUB=	yes
GH_ACCOUNT=	cvxgrp

# OPT: upstream defaults to -march=native, which packages must not use
MAKE_ARGS=	BLASLDFLAGS="-lopenblas" \
		OPT="-O3 -fno-math-errno"

ALL_TARGET=	default

post-install:
	@${STRIP_CMD} ${STAGEDIR}${PREFIX}/lib/*.so

do-test:
	cd ${WRKSRC} && \
		${SETENV} ${MAKE_ENV} ${MAKE_CMD} ${MAKE_ARGS} out/run_tests_direct && \
		out/run_tests_direct

# tests as of 3.4.0: ALL TESTS PASSED (127 run, 21 skipped)

.include <bsd.port.mk>
