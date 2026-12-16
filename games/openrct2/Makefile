PORTNAME=	openrct2
DISTVERSIONPREFIX=	v
DISTVERSION=	0.5.8
CATEGORIES=	games
MASTER_SITES=	https://github.com/OpenRCT2/title-sequences/releases/download/v0.5.6/:sequence \
		https://github.com/OpenRCT2/objects/releases/download/v1.8.1/:object \
		https://github.com/OpenRCT2/OpenMusic/releases/download/v1.6.1/:openmsx \
		https://github.com/OpenRCT2/OpenSoundEffects/releases/download/v1.0.6/:opensfx \
		https://github.com/OpenRCT2/replays/releases/download/v0.0.99/:replay
DISTFILES=	title-sequences.zip:sequence \
		objects.zip:object \
		openmusic.zip:openmsx \
		opensound.zip:opensfx \
		replays.zip:replay
DIST_SUBDIR=	${PORTNAME}/${DISTVERSION}

MAINTAINER=	pkubaj@FreeBSD.org
COMMENT=	Open source re-implementation of RollerCoaster Tycoon 2
WWW=		https://openrct2.io/

LICENSE=	GPLv3+
LICENSE_FILE=	${WRKSRC}/licence.txt

NOT_FOR_ARCHS=	powerpc powerpc64 powerpcspe
NOT_FOR_ARCHS_REASON=	Only for little-endian architectures

BUILD_DEPENDS=	nlohmann-json>0:devel/nlohmann-json
LIB_DEPENDS=	libicuuc.so:devel/icu \
		libpng.so:graphics/png \
		libzip.so:archivers/libzip \
		libzstd.so:archivers/zstd
TEST_DEPENDS=	googletest>0:devel/googletest

USES=		cmake:testing compiler:c++17-lang desktop-file-utils \
		localbase:ldflags pkgconfig sdl shared-mime-info ssl
USE_GITHUB=	yes
GH_ACCOUNT=	OpenRCT2
GH_PROJECT=	OpenRCT2
USE_LDCONFIG=	yes
USE_SDL=	sdl2

# Discord-RPC is not in ports, so do not let CMake probe for it
CMAKE_ON=	BUILD_SHARED_LIBS DISABLE_DISCORD_RPC
CMAKE_TESTING_ON=	WITH_TESTS
# Replays are supplied via DISTFILES; unlike the other assets this download
# has no SKIP_IF_EXISTS guard, so it would run even with them already staged.
CMAKE_TESTING_OFF=	DOWNLOAD_REPLAYS

# libzip.pc puts -Wl,-R/usr/local/lib ahead of the build tree in RUNPATH, so
# openrct2-cli run during the build would load an installed libopenrct2.so.
MAKE_ENV+=	LD_LIBRARY_PATH=${BUILD_WRKSRC}

OPTIONS_DEFINE=		DOCS FLAC FREETYPE HTTP OPENGL SCRIPTING VORBIS
OPTIONS_DEFAULT=	FLAC FREETYPE HTTP OPENGL SCRIPTING VORBIS

HTTP_DESC=	Server list, object download and update check via cURL
SCRIPTING_DESC=	Plugin support via bundled QuickJS-ng

FLAC_LIB_DEPENDS=	libFLAC.so:audio/flac
FLAC_CMAKE_BOOL_OFF=	DISABLE_FLAC
FREETYPE_LIB_DEPENDS=	libfontconfig.so:x11-fonts/fontconfig \
			libfreetype.so:print/freetype2
FREETYPE_CMAKE_BOOL_OFF=	DISABLE_TTF
HTTP_LIB_DEPENDS=	libcurl.so:ftp/curl
HTTP_CMAKE_BOOL_OFF=	DISABLE_HTTP
OPENGL_USES=		gl
OPENGL_USE=		GL=gl
OPENGL_CMAKE_BOOL_OFF=	DISABLE_OPENGL
SCRIPTING_CMAKE_BOOL=	ENABLE_SCRIPTING
VORBIS_LIB_DEPENDS=	libogg.so:audio/libogg \
			libvorbisfile.so:audio/libvorbis
VORBIS_CMAKE_BOOL_OFF=	DISABLE_VORBIS

post-patch:
	${MKDIR} ${WRKSRC}/data/sequence
	${MKDIR} ${WRKSRC}/data/object
	${MKDIR} ${WRKSRC}/data/assetpack
	${CP} ${WRKDIR}/*.parkseq ${WRKSRC}/data/sequence/
	${CP} -r ${WRKDIR}/official ${WRKDIR}/rct1 ${WRKDIR}/rct2 \
		${WRKDIR}/rct2tt ${WRKDIR}/rct2ww ${WRKDIR}/object/official \
		${WRKSRC}/data/object/
	${CP} -r ${WRKDIR}/assetpack ${WRKSRC}/data/
	${MKDIR} ${WRKSRC}/test/tests/testdata/replays
	${CP} ${WRKDIR}/*.parkrep ${WRKSRC}/test/tests/testdata/replays/

.include <bsd.port.mk>
