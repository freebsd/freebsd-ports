PORTNAME=	bitwuzla # successor of Boolector
DISTVERSION=	0.11.1
CATEGORIES=	math

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	SMT solver for the theories of fixed-size bit-vectors
WWW=		https://bitwuzla.github.io/ \
		https://github.com/bitwuzla/bitwuzla

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/COPYING

BUILD_DEPENDS=	gmp>0:math/gmp \
		cmake:devel/cmake \
		${LOCALBASE}/lib/symfpu.a:math/symfpu
LIB_DEPENDS=	libcryptominisat5.so:math/cryptominisat \
		libgmp.so:math/gmp \
		libmpfr.so:math/mpfr
TEST_DEPENDS=	googletest>0:devel/googletest

USES=		compiler:c++17-lang localbase:ldflags meson pkgconfig python:build
USE_GITHUB=	yes
USE_LDCONFIG=	yes

GH_TUPLE=	arminbiere:cadical:rel-3.0.1:cadical_rel_3_0_1 \
		microsoft:mimalloc:v2.5.2:mimalloc_2_5_2

MESON_ARGS=	-Ddefault_library=shared \
		-Dtesting=disabled \
		-Dextra_libdirs=${LOCALBASE}/lib

BINARY_ALIAS=	git=false

post-extract:
	@${MKDIR} ${WRKSRC}/subprojects
	@${MV} ${WRKDIR}/cadical-rel-3.0.1 ${WRKSRC}/subprojects/
	@${MV} ${WRKDIR}/mimalloc-2.5.2 ${WRKSRC}/subprojects/
	@cd ${WRKSRC}/subprojects/cadical-rel-3.0.1 && \
		${CP} -r ${WRKSRC}/subprojects/packagefiles/cadical/* . && \
		${PATCH} -p1 < ${WRKSRC}/subprojects/packagefiles/cadical/0001-restore-clauses-before-observing-weakened-var.patch && \
		${PATCH} -p1 < ${WRKSRC}/subprojects/packagefiles/cadical/0002-prefix-bundled-kitten-symbols.patch
	@cd ${WRKSRC}/subprojects/mimalloc-2.5.2 && \
		${CP} -r ${WRKSRC}/subprojects/packagefiles/mimalloc/* .

do-test:
	@cd ${WRKSRC} && \
		${SETENV} ${CONFIGURE_ENV} ${CONFIGURE_CMD} ${CONFIGURE_ARGS} -Dtesting=enabled && \
		cd ${BUILD_WRKSRC} && \
		${DO_MAKE_BUILD} test

# tests as of 0.11.1:
# Ok:                4799
# Fail:              0

.include <bsd.port.mk>
