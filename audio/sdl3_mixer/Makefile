PORTNAME=	sdl3_mixer
DISTVERSION=	3.2.6
CATEGORIES=	audio
MASTER_SITES=	https://github.com/libsdl-org/SDL_mixer/releases/download/release-${DISTVERSION}/
DISTNAME=	SDL3_mixer-${DISTVERSION}

MAINTAINER=	multimedia@FreeBSD.org
COMMENT=	Library providing decoding of audio formats, mixing, various DSP processing effects and positional audio
WWW=		https://github.com/libsdl-org/SDL_mixer

LICENSE=	Zlib
LICENSE_FILE=	${WRKSRC}/LICENSE.txt

LIB_DEPENDS=	libFLAC.so:audio/flac \
		libfluidsynth.so:audio/fluidsynth \
		libgme.so:audio/libgme \
		libmpg123.so:audio/mpg123 \
		libopusfile.so:audio/opusfile \
		libwavpack.so:audio/wavpack \
		libvorbisfile.so:audio/libvorbis \
		libxmp.so:audio/libxmp

USES=		cmake pkgconfig sdl
USE_LDCONFIG=	yes
USE_SDL=	sdl3

CMAKE_OFF=	SDLMIXER_DEPS_SHARED \
		SDLMIXER_EXAMPLES \
		SDLMIXER_FLAC_DRFLAC \
		SDLMIXER_INSTALL_CPACK \
		SDLMIXER_MIDI_TIMIDITY \
		SDLMIXER_MP3_DRMP3 \
		SDLMIXER_TESTS \
		SDLMIXER_VORBIS_STB

PLIST_SUB=	SHLIB_VERSION=0.${DISTVERSION:R:E}.${DISTVERSION:E}

.include <bsd.port.mk>
