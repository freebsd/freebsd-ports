PORTNAME=	fooyin
DISTVERSIONPREFIX=	v
DISTVERSION=	0.16.2
CATEGORIES=	audio multimedia

MAINTAINER=	ports@FreeBSD.org
COMMENT=	foobar2000 inspired audio player
WWW=		https://github.com/fooyin/fooyin

LICENSE=	GPL-3.0-only
LICENSE_FILE=	${WRKSRC}/COPYING

NOT_FOR_ARCHS=  armv7 i386 powerpc
NOT_FOR_ARCHS_REASON=	Fails to build on 32-bit platforms with various errors

LIB_DEPENDS=	libavformat.so:multimedia/ffmpeg \
		libgme.so:audio/libgme \
		libicui18n.so:devel/icu \
		libkdsingleapplication-qt6.so:devel/kdsingleapplication \
		libQCoro6Core.so:devel/qcoro \
		libtag.so:audio/taglib

USES=		cmake compiler:c++23-lang desktop-file-utils gl libarchive \
		pkgconfig qt:6 sdl xorg
USE_GL=		opengl
USE_QT=		base sqldriver-sqlite svg tools:build
USE_SDL=	sdl2
USE_XORG=	x11 xcb

USE_GITHUB=	yes

CXXFLAGS+=	-fexperimental-library

CMAKE_OFF=	BUILD_ALSA \
		BUILD_CCACHE \
		CMAKE_CXX_EXTENSIONS
CMAKE_ON=	CMAKE_DISABLE_FIND_PACKAGE_ALSA \
		CMAKE_DISABLE_FIND_PACKAGE_Cdio \
		CMAKE_DISABLE_FIND_PACKAGE_Ebur128 \
		CMAKE_DISABLE_FIND_PACKAGE_FLAC \
		CMAKE_DISABLE_FIND_PACKAGE_Jack \
		CMAKE_DISABLE_FIND_PACKAGE_Mpg123 \
		CMAKE_DISABLE_FIND_PACKAGE_OpenMpt \
		CMAKE_DISABLE_FIND_PACKAGE_OpusFile \
		CMAKE_DISABLE_FIND_PACKAGE_PipeWire \
		CMAKE_DISABLE_FIND_PACKAGE_projectM4 \
		CMAKE_DISABLE_FIND_PACKAGE_PulseAudio \
		CMAKE_DISABLE_FIND_PACKAGE_SndFile \
		CMAKE_DISABLE_FIND_PACKAGE_SoundTouch \
		CMAKE_DISABLE_FIND_PACKAGE_SoXR \
		CMAKE_DISABLE_FIND_PACKAGE_Vorbis

.include <bsd.port.mk>
