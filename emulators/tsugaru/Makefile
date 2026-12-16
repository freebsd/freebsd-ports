PORTNAME=	tsugaru
DISTVERSIONPREFIX=	v
DISTVERSION=	20260522
CATEGORIES=	emulators

MAINTAINER=	benoit.felix@outlook.com
COMMENT=	Fujitsu FM Towns emulator
WWW=		https://github.com/captainys/TOWNSEMU

LICENSE=	BSD3CLAUSE
LICENSE_FILE=	${WRKSRC}/LICENSE

ONLY_FOR_ARCHS=		aarch64 amd64 powerpc64le riscv64
ONLY_FOR_ARCHS_REASON=	requires a 64-bit little-endian CPU

LIB_DEPENDS=	libasound.so:audio/alsa-lib
RUN_DEPENDS=	${LOCALBASE}/lib/alsa-lib/libasound_module_pcm_oss.so:audio/alsa-plugins

USES=		cmake gl localbase:ldflags xorg
USE_GITHUB=	yes
GH_ACCOUNT=	captainys
GH_PROJECT=	TOWNSEMU
GH_TUPLE=	captainys:public:8cabce7e045b23ad68fdb8592aeacd8d9101e362:public/gui/src/public
USE_GL=		gl glu
USE_XORG=	x11

CMAKE_ARGS=		-DCMAKE_POLICY_VERSION_MINIMUM=3.5
CMAKE_SOURCE_PATH=	${WRKSRC}/src

ALL_TARGET=	Tsugaru_CUI

PLIST_FILES=	bin/Tsugaru_CUI

OPTIONS_DEFINE=		GUI
OPTIONS_DEFAULT=	GUI

GUI_DESC=	Build the graphical front end (Tsugaru_GUI)

GUI_PLIST_FILES=	bin/Tsugaru_GUI ${DATADIR}/ja.uitxt

post-patch:
	@${REINPLACE_CMD} -e 's|%%DATADIR%%|${DATADIR}|' \
		${WRKSRC}/gui/src/main_gui/fsguiapp.cpp

# The GUI is a separate CMake project that reuses the emulator's
# source directories, so it is configured and built on its own.
post-build-GUI-on:
	${SETENV} ${CONFIGURE_ENV} ${CMAKE_BIN} ${CMAKE_ARGS} \
		-S ${WRKSRC}/gui/src -B ${WRKDIR}/.build-gui
	${SETENV} ${MAKE_ENV} ${CMAKE_BIN} --build ${WRKDIR}/.build-gui \
		--target Tsugaru_GUI --parallel ${MAKE_JOBS_NUMBER}

do-install:
	${INSTALL_PROGRAM} ${BUILD_WRKSRC}/main_cui/Tsugaru_CUI \
		${STAGEDIR}${PREFIX}/bin

post-install-GUI-on:
	${INSTALL_PROGRAM} ${WRKDIR}/.build-gui/main_gui/Tsugaru_GUI \
		${STAGEDIR}${PREFIX}/bin
	@${MKDIR} ${STAGEDIR}${DATADIR}
	${INSTALL_DATA} ${WRKSRC}/gui/src/main_gui/rc/ja.uitxt \
		${STAGEDIR}${DATADIR}

.include <bsd.port.mk>
