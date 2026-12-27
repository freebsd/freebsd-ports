PORTNAME=		gemrb
DISTVERSIONPREFIX=	v
DISTVERSION=		0.9.6
CATEGORIES=		games emulators

PATCH_SITES=	https://github.com/gemrb/gemrb/commit/
PATCHFILES=	d53850aab6100f8a414b207557630f717eb457f2.patch?full_index=1:-p1 \
		4558979f52d2e6d40991ce54c6de321e4053a4a9.patch?full_index=1:-p1 \
		48eadff0a2633d7c1ee6290fad4f35da91b3f7ee.patch?full_index=1:-p1 \
		669fde708b9fe0ca7fc00b2409db5c7b56272931.patch?full_index=1:-p1

MAINTAINER=	pkubaj@FreeBSD.org
COMMENT=	GemRB (Game engine made with preRendered Background)
WWW=		https://gemrb.org/

LICENSE=	GPLv2+ MIT CC-BY-3.0 CC-BY-4.0 CC-BY-SA-3.0 CC-BY-SA-4.0 CC0-1.0 OFL11
LICENSE_COMB=	multi
LICENSE_FILE_GPLv2+ =	${WRKSRC}/COPYING

TEST_DEPENDS=	googletest>0:devel/googletest

USES=		cmake:testing compiler:c++14-lang iconv python sdl shebangfix
SHEBANG_FILES=	admin/extend2da.py
USE_GITHUB=	yes
USE_SDL=	sdl2

CMAKE_ARGS=	-DCMAKE_BUILD_TYPE=Release \
		-DLAYOUT=fhs \
		-DPYTHON_VERSION=Auto \
		-DSANITIZE=None \
		-DSDL_BACKEND=SDL2
CMAKE_OFF=	DISABLE_WERROR \
		INSOURCEBUILD \
		STATIC_LINK \
		USE_TRACY
CMAKE_TESTING_ON=	USE_TESTS

SUB_FILES=	pkg-message

OPTIONS_DEFINE=		DOCS OPENGL
OPTIONS_DEFAULT=	FREETYPE OPENAL OPENGL PNG SDLMIXER VORBIS

OPTIONS_GROUP=		AUDIO RESOURCE
OPTIONS_GROUP_AUDIO=	OPENAL SDLMIXER
OPTIONS_GROUP_RESOURCE=	DEMO FREETYPE PNG VLC VORBIS

OPTIONS_SUB=		yes

# The license of the two tracks allows using them in the game, but not
# redistributing them.
DEMO_DESC=		Music for the demo (not redistributable)
DEMO_GH_ACCOUNT=	gemrb:demo
DEMO_GH_PROJECT=	gemrb-assets:demo
DEMO_GH_TAGNAME=	5b5dcde:demo

FREETYPE_LIB_DEPENDS=	libfreetype.so:print/freetype2
FREETYPE_CMAKE_BOOL=	USE_FREETYPE

OPENAL_USES=		openal:al
OPENAL_CMAKE_BOOL=	USE_OPENAL

OPENGL_USES=		gl
OPENGL_USE=		gl=opengl
OPENGL_CMAKE_ON=	-DOPENGL_BACKEND=OpenGL
OPENGL_CMAKE_OFF=	-DOPENGL_BACKEND=None

PNG_LIB_DEPENDS=	libpng.so:graphics/png
PNG_CMAKE_BOOL=		USE_PNG

SDLMIXER_DESC=		Audio support via SDL_mixer
SDLMIXER_USE=		sdl=mixer2
SDLMIXER_CMAKE_BOOL=	USE_SDLMIXER

VLC_DESC=		Movies of the EE and Mac releases via libVLC
VLC_LIB_DEPENDS=	libvlc.so:multimedia/vlc
VLC_CMAKE_BOOL=		USE_LIBVLC

VORBIS_LIB_DEPENDS=	libvorbisfile.so:audio/libvorbis
VORBIS_CMAKE_BOOL=	USE_VORBIS

PLIST_SUB=	PORTVERSION=${PORTVERSION}

post-extract-DEMO-on:
	${MKDIR} ${WRKSRC}/demo/music/mx0100
	${INSTALL_DATA} ${WRKSRC_demo}/demo/audio/whispers-seamless.ogg ${WRKSRC}/demo/music/mx0100/mx0100a.ogg
	${MKDIR} ${WRKSRC}/demo/music/theme
	${INSTALL_DATA} ${WRKSRC_demo}/demo/audio/themea.ogg ${WRKSRC}/demo/music/theme

post-install:
	${RM} ${STAGEDIR}${ETCDIR}/GemRB.cfg

.include <bsd.port.mk>
