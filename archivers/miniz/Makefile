PORTNAME=	miniz
DISTVERSION=	3.1.2
PORTREVISION=	1
CATEGORIES=	archivers

MAINTAINER=	hiroo@FreeBSD.org
COMMENT=	Single C source file zlib-replacement library
WWW=		https://github.com/richgel999/miniz/

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		cmake

USE_GITHUB=	yes
GH_ACCOUNT=	richgel999
USE_LDCONFIG=	yes

CMAKE_ARGS=	-DCMAKE_BUILD_TYPE=Release
CMAKE_ON=	BUILD_SHARED_LIBS
CMAKE_OFF=	INSTALL_PROJECT
INSTALL_TARGET=	install

OPTIONS_DEFINE=	TEST

TEST_CMAKE_ON=	-DBUILD_TESTS=ON

do-install:
	${INSTALL_LIB} ${BUILD_WRKSRC}/libminiz.so.${DISTVERSION} ${STAGEDIR}${PREFIX}/lib
	${INSTALL_DATA} ${BUILD_WRKSRC}/libminiz.so.${DISTVERSION:R:R} ${STAGEDIR}${PREFIX}/lib
	${INSTALL_DATA} ${BUILD_WRKSRC}/libminiz.so ${STAGEDIR}${PREFIX}/lib
	${MKDIR} ${STAGEDIR}${PREFIX}/include/${PORTNAME}
	${INSTALL_DATA} ${WRKSRC}/miniz.h ${STAGEDIR}${PREFIX}/include/${PORTNAME}
	${INSTALL_DATA} ${WRKSRC}/miniz_common.h ${STAGEDIR}${PREFIX}/include/${PORTNAME}
	${INSTALL_DATA} ${WRKSRC}/miniz_tdef.h ${STAGEDIR}${PREFIX}/include/${PORTNAME}
	${INSTALL_DATA} ${WRKSRC}/miniz_tinfl.h ${STAGEDIR}${PREFIX}/include/${PORTNAME}
	${INSTALL_DATA} ${WRKSRC}/miniz_zip.h ${STAGEDIR}${PREFIX}/include/${PORTNAME}
	${INSTALL_DATA} ${BUILD_WRKSRC}/miniz_export.h ${STAGEDIR}${PREFIX}/include/${PORTNAME}
	${MKDIR} ${STAGEDIR}${PREFIX}/libdata/pkgconfig
	${INSTALL_DATA} ${BUILD_WRKSRC}/miniz.pc ${STAGEDIR}${PREFIX}/libdata/pkgconfig

do-test:
	cd ${BUILD_WRKSRC}; ninja test

.include <bsd.port.mk>
