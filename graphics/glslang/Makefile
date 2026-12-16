PORTNAME=	glslang
DISTVERSION=	16.7.0
PORTREVISION=	1
CATEGORIES=	graphics

MAINTAINER=	tagattie@FreeBSD.org
COMMENT=	OpenGL and OpenGL ES shader front end and validator
WWW=		https://www.khronos.org/opengles/sdk/tools/Reference-Compiler/ \
		https://github.com/KhronosGroup/glslang

LICENSE=	APACHE20 BSD2CLAUSE BSD3CLAUSE GPLv3+ MIT
LICENSE_COMB=	multi
LICENSE_FILE=	${WRKSRC}/LICENSE.txt

BUILD_DEPENDS=	spirv-tools>=2024.4.r2:graphics/spirv-tools
RUN_DEPENDS=	spirv-tools>0:graphics/spirv-tools
TEST_DEPENDS=	bash:shells/bash \
		gmake:devel/gmake

USES=		cmake:testing compiler:c++11-lib python:build shebangfix

USE_GITHUB=	yes
GH_ACCOUNT=	KhronosGroup

SHEBANG_FILES=	Test/runtests

CMAKE_ON=	ALLOW_EXTERNAL_SPIRV_TOOLS

PORTSCOUT=	limit:^[0-9]+\.	# avoid tags like sdk-candidate-26-jul-2020

PLIST_SUB=	SOVERSION_FULL=${DISTVERSION} \
		SOVERSION_MAJOR=${DISTVERSION:R:R}

do-configure:
	${MKDIR} ${CONFIGURE_WRKSRC}-static
	cd ${CONFIGURE_WRKSRC}-static && \
	${SETENVI} ${WRK_ENV} ${CONFIGURE_ENV} ${CMAKE_BIN} \
		${CMAKE_ARGS} -DBUILD_SHARED_LIBS:BOOL=OFF ${CMAKE_SOURCE_PATH}
	${MKDIR} ${CONFIGURE_WRKSRC}-shared
	cd ${CONFIGURE_WRKSRC}-shared && \
	${SETENVI} ${WRK_ENV} ${CONFIGURE_ENV} ${CMAKE_BIN} \
		${CMAKE_ARGS} -DBUILD_SHARED_LIBS:BOOL=ON ${CMAKE_SOURCE_PATH}

do-build:
	cd ${BUILD_WRKSRC}-static && ${DO_MAKE_BUILD} ${ALL_TARGET}
	cd ${BUILD_WRKSRC}-shared && ${DO_MAKE_BUILD} ${ALL_TARGET}

do-install:
	cd ${INSTALL_WRKSRC}-static && \
	${SETENVI} ${WRK_ENV} ${MAKE_ENV} ${FAKEROOT} \
		${MAKE_CMD} ${MAKE_FLAGS} ${MAKEFILE} ${MAKE_ARGS} ${INSTALL_TARGET}
	cd ${INSTALL_WRKSRC}-shared && \
	${SETENVI} ${WRK_ENV} ${MAKE_ENV} ${FAKEROOT} \
		${MAKE_CMD} ${MAKE_FLAGS} ${MAKEFILE} ${MAKE_ARGS} ${INSTALL_TARGET}

do-test:
	cd ${BUILD_WRKSRC}-shared && ${SETENV} ${TEST_ENV} ctest
	cd ${WRKSRC}/Test && \
	${SETENV} ${TEST_ENV} ./runtests localResults ${STAGEDIR}${PREFIX}/bin/glslang

.include <bsd.port.mk>
