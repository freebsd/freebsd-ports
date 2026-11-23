PORTNAME=	mutsu
DISTVERSION=	g20261109
CATEGORIES=	emulators

MAINTAINER=	benoit.felix@outlook.com
COMMENT=	Fujitsu FM-7 and FM77AV emulator
WWW=		https://github.com/captainys/77AVEMU

LICENSE=	BSD3CLAUSE
LICENSE_FILE=	${WRKSRC}/LICENSE

LIB_DEPENDS=	libasound.so:audio/alsa-lib
RUN_DEPENDS=	${LOCALBASE}/lib/alsa-lib/libasound_module_pcm_oss.so:audio/alsa-plugins

USES=		cmake gl localbase:ldflags xorg
USE_GITHUB=	yes
GH_ACCOUNT=	captainys
GH_PROJECT=	77AVEMU
GH_TAGNAME=	8212b226393972db4db46b60b05ff78362b982ee
# Mutsu reuses parts of Tsugaru (FM Towns emulator) and looks for
# its sources in a TOWNSEMU folder inside the source tree.
GH_TUPLE=	captainys:TOWNSEMU:v20260522:townsemu/TOWNSEMU \
		captainys:public:b7281af5cd97235e7139b3235df1ac39009fcd1c:public/gui/src/public
USE_GL=		gl glu
USE_XORG=	x11

CMAKE_ARGS=		-DCMAKE_POLICY_VERSION_MINIMUM=3.5
CMAKE_SOURCE_PATH=	${WRKSRC}/src

ALL_TARGET=	Mutsu_CUI

PLIST_FILES=	bin/Mutsu_CUI

OPTIONS_DEFINE=	GUI
OPTIONS_DEFAULT=GUI

GUI_DESC=	Build the graphical front end (Mutsu_GUI)

GUI_PLIST_FILES=	bin/Mutsu_GUI

# The GUI is a separate CMake project that reuses the emulator's
# source directories, so it is configured and built on its own.
post-build-GUI-on:
	${SETENV} ${CONFIGURE_ENV} ${CMAKE_BIN} ${CMAKE_ARGS} \
		-S ${WRKSRC}/gui/src -B ${WRKDIR}/.build-gui
	${SETENV} ${MAKE_ENV} ${CMAKE_BIN} --build ${WRKDIR}/.build-gui \
		--target Mutsu_GUI --parallel ${MAKE_JOBS_NUMBER}

do-install:
	${INSTALL_PROGRAM} ${BUILD_WRKSRC}/main_cui/Mutsu_CUI \
		${STAGEDIR}${PREFIX}/bin

post-install-GUI-on:
	${INSTALL_PROGRAM} ${WRKDIR}/.build-gui/main_gui/Mutsu_GUI \
		${STAGEDIR}${PREFIX}/bin

.include <bsd.port.mk>
