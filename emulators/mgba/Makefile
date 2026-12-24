PORTNAME=	mgba
DISTVERSION=	0.11.0
CATEGORIES=	emulators

MAINTAINER=	pkubaj@FreeBSD.org
COMMENT=	Game Boy Advance (GBA) emulator/debugger
WWW=		https://mgba.io

# res/fceux.ttf (built into mgba-qt) is CC-BY-NC-3.0,
# res/scripts/demos/SourceSans3-Regular.otf is OFL11
LICENSE=	MPL20 BSD3CLAUSE CC-BY-NC-3.0 OFL11
LICENSE_COMB=	multi
LICENSE_FILE_BSD3CLAUSE=	${WRKSRC}/src/third-party/inih/LICENSE.txt
LICENSE_FILE_MPL20=	${WRKSRC}/LICENSE

LIB_DEPENDS=	libepoxy.so:graphics/libepoxy \
		libfreetype.so:print/freetype2 \
		libjson-c.so:devel/json-c \
		libpng.so:graphics/png \
		libzip.so:archivers/libzip
TEST_DEPENDS=	cmocka>0:sysutils/cmocka

USES=		cmake:testing compiler:c++17-lang gl localbase:ldflags lua \
		pkgconfig sdl sqlite:3

USE_GITHUB=	yes
GH_ACCOUNT=	mgba-emu

USE_GL=		egl gl

USE_LDCONFIG=	yes

USE_SDL=	sdl3

# libelf is in base and has no pkg-config file
CMAKE_ARGS=	-DCMAKE_INSTALL_DOCDIR:STRING="${DOCSDIR}" \
		-DSDL_VERSION:STRING=3 \
		-Dlibelf_FOUND:BOOL=ON \
		-Dlibelf_LIBRARIES:STRING=elf
CMAKE_ON=	BUILD_GL BUILD_HEADLESS SKIP_GIT USE_ELF USE_FREETYPE \
		USE_JSON_C USE_LIBZIP USE_LZMA USE_SQLITE3 USE_ZLIB
CMAKE_OFF=	BUILD_GLES2 USE_DISCORD_RPC USE_MINIZIP
CMAKE_TESTING_ON=	BUILD_CINEMA BUILD_SUITE

TEST_ENV=	QT_QPA_PLATFORM=offscreen

OPTIONS_DEFINE=	DEBUGGERS DOCS FFMPEG LIBRETRO QT6
OPTIONS_DEFAULT=	DEBUGGERS FFMPEG LIBRETRO QT6
OPTIONS_SUB=	yes

DEBUGGERS_DESC=	Debugging infrastructure (CLI debugger, GDB remote stub)
FFMPEG_DESC=	FFmpeg video recording support
LIBRETRO_DESC=	libretro core
QT6_DESC=	Qt 6 frontend

DEBUGGERS_USES=		libedit
DEBUGGERS_CMAKE_BOOL=	ENABLE_DEBUGGERS ENABLE_GDB_STUB USE_EDITLINE

FFMPEG_LIB_DEPENDS=	libavcodec.so:multimedia/ffmpeg
FFMPEG_CMAKE_BOOL=	USE_FFMPEG

LIBRETRO_CMAKE_BOOL=	BUILD_LIBRETRO
LIBRETRO_CMAKE_ON=	-DLIBRETRO_LIBDIR:PATH="${PREFIX}/lib/libretro"
LIBRETRO_CONFLICTS_INSTALL=	libretro-mgba

QT6_USES=		desktop-file-utils qt:6
QT6_USE=		QT=base,multimedia,tools:build
QT6_CMAKE_BOOL=		BUILD_QT
QT6_CMAKE_ON=		-DFORCE_QT_VERSION:STRING=6

.include <bsd.port.mk>
