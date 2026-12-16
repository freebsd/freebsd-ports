PORTNAME=	slade
PORTVERSION=	3.2.7
CATEGORIES=	games

MAINTAINER=	danfe@FreeBSD.org
COMMENT=	Modern editor for Doom-engine based games and source ports
WWW=		https://slade.mancubus.net/

LICENSE=	GPL-2.0-or-later

BUILD_DEPENDS=	zip:archivers/zip
LIB_DEPENDS=	libfmt.so:devel/libfmt \
		libfreeimage.so:graphics/freeimage \
		libfreetype.so:print/freetype2 \
		libftgl.so:graphics/ftgl \
		libmpg123.so:audio/mpg123 \
		libsfml-system.so:multimedia/sfml2

USE_GITHUB=	yes
GH_ACCOUNT=	sirjuddington
GH_PROJECT=	${PORTNAME:tu}

USES=		cmake compiler:c++17-lang desktop-file-utils gl pkgconfig
USE_WX=		3.2
USE_GL=		gl glu

CMAKE_ARGS=	-DwxWidgets_CONFIG_EXECUTABLE:FILEPATH="${WX_CONFIG}" \
		-DNO_WEBVIEW:BOOL=ON -DUSE_SYSTEM_FMT:BOOL=ON

PLIST_FILES=	bin/slade share/slade3/slade.pk3 \
		share/applications/net.mancubus.SLADE.desktop \
		share/metainfo/net.mancubus.SLADE.metainfo.xml \
		share/icons/hicolor/scalable/apps/net.mancubus.SLADE.svg

OPTIONS_DEFINE=	FLUIDSYNTH GTK3 LUA
OPTIONS_DEFAULT=	FLUIDSYNTH LUA

FLUIDSYNTH_LIB_DEPENDS=	libfluidsynth.so:audio/fluidsynth
FLUIDSYNTH_RUN_DEPENDS=	${LOCALBASE}/share/sounds/sf2/FluidR3_GM.sf2:audio/fluid-soundfont
FLUIDSYNTH_CMAKE_OFF=	-DNO_FLUIDSYNTH:BOOL=ON

GTK3_CMAKE_OFF=		-DWX_GTK3:BOOL=OFF
GTK3_VARS_OFF=		WANT_WXGTK_VER=2

LUA_USES=		lua
LUA_CMAKE_OFF=		-DNO_LUA:BOOL=ON

post-patch:
	@${REINPLACE_CMD} -e 's,"alsa","oss", ; \
		/share\/sounds\/sf2/s,/usr,${LOCALBASE},g' \
			${WRKSRC}/src/Audio/MIDIPlayer.cpp

.include <bsd.port.mk>
