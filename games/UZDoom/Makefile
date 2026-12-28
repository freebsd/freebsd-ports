PORTNAME=	UZDoom
DISTVERSION=	5.0.5
CATEGORIES=	games

MAINTAINER=	pkubaj@FreeBSD.org
COMMENT=	Feature centric source port for Doom-engine games
WWW=		https://github.com/UZDoom/UZDoom

LICENSE=		GPLv3+
LICENSE_NAME_NONFREE=	Assets based on commercial games (may not be sold)
LICENSE_FILE=		${WRKSRC}/LICENSE
LICENSE_FILE_NONFREE=	${WRKSRC}/wadsrc_extra/nonfree/license.md
LICENSE_PERMS_NONFREE=	dist-mirror pkg-mirror auto-accept

NOT_FOR_ARCHS=		armv6 armv7 i386 powerpc powerpcspe
NOT_FOR_ARCHS_REASON=	upstream only supports 64-bit platforms

LIB_DEPENDS=	libdbus-1.so:devel/dbus \
		libmpg123.so:audio/mpg123 \
		libopenal.so:audio/openal-soft \
		libsndfile.so:audio/libsndfile \
		libvpx.so:multimedia/libvpx \
		libwebpdecoder.so:graphics/webp
RUN_DEPENDS=	${LOCALBASE}/lib/libvulkan.so:graphics/vulkan-loader

USES=		cmake desktop-file-utils localbase pkgconfig python:build \
		sdl shared-mime-info
USE_GITHUB=	yes
USE_SDL=	sdl2

DATADIR=	${PREFIX}/share/games/uzdoom
DOCSDIR=	${PREFIX}/share/doc/uzdoom

CMAKE_OFF=	DYN_MPG123 DYN_OPENAL DYN_SNDFILE ENABLE_IWYU \
		FORCE_INTERNAL_WEBP SEND_ANON_STATS
MAKE_ENV+=	GIT_DESCRIBE=${DISTVERSION} \
		SOURCE_DATE_EPOCH=$$(${SED} -n 's/^TIMESTAMP = //p' ${DISTINFO_FILE})
CXXFLAGS+=	-DSHARE_DIR=\\\"${PREFIX}/share\\\"

PORTSCOUT=	limit:^[0-9]+\.[0-9]+\.[0-9]+$$

OPTIONS_DEFINE=		ALSA DOCS LTO NONFREE
OPTIONS_SINGLE=		WSI
OPTIONS_SINGLE_WSI=	WAYLAND X11
OPTIONS_DEFAULT=	LTO NONFREE WAYLAND
OPTIONS_SUB=		yes
ALSA_DESC=		MIDI output to ALSA sequencer devices
NONFREE_DESC=		Assets based on commercial games (may not be sold)
WSI_DESC=		Vulkan window system integration

ALSA_LIB_DEPENDS=	libasound.so:audio/alsa-lib
ALSA_CMAKE_BOOL_OFF=	CMAKE_DISABLE_FIND_PACKAGE_ALSA
LTO_CMAKE_BOOL_OFF=	FORCE_NO_LTO
NONFREE_CMAKE_BOOL=	BUILD_NONFREE
NONFREE_VARS=		LICENSE+=NONFREE LICENSE_COMB=multi
WAYLAND_CMAKE_BOOL=	VULKAN_USE_WAYLAND
X11_CMAKE_BOOL=		VULKAN_USE_XLIB
X11_USES=		xorg
X11_USE=		XORG=x11

.include "${.CURDIR}/../doom-data/Makefile.include"

.include <bsd.port.options.mk>

# clang 19 PCH: std::__va_list mismatches __builtin_va_list on aarch64
.if ${ARCH} == aarch64
CMAKE_OFF+=	USE_PCH
.endif

post-install-DOCS-off:
	@${RM} -r ${STAGEDIR}${DOCSDIR}

.include <bsd.port.mk>
