PORTNAME=	polyphone
DISTVERSION=	2.7.4
PORTREVISION=	1
CATEGORIES=	audio

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Graphical user interface for editing soundfont (sf2 and sfz) files
WWW=		https://www.polyphone.io/en \
		https://github.com/davy7125/polyphone

LICENSE=	GPLv3
LICENSE_FILE=	${WRKSRC}/../LICENSE.txt

LIB_DEPENDS=	libasound.so:audio/alsa-lib \
		libFLAC.so:audio/flac \
		libjack.so:audio/jack \
		libogg.so:audio/libogg \
		libportaudio.so:audio/portaudio \
		librtaudio.so:audio/rtaudio \
		librtmidi.so:audio/rtmidi \
		libsndfile.so:audio/libsndfile \
		libstk.so:audio/stk \
		libvorbisfile.so:audio/libvorbis

USES=		cmake compiler:c++11-lang desktop-file-utils dos2unix gl gnome pkgconfig qt:6 shared-mime-info ssl xorg
DOS2UNIX_FILES=	editor/tree/treeitemdelegate.cpp
USE_GL=		gl
USE_QT=		base svg tools:build
USE_GNOME=	glib20
USE_CXXSTD=	c++11

USE_GITHUB=	yes
GH_ACCOUNT=	davy7125

CMAKE_ARGS=	-DPOLYPHONE_QT_VERSION=6
CXXFLAGS+=	-D__UNIX_JACK__
LIBS+=		-lssl -lcrypto
LDFLAGS+=	`pkg-config --libs alsa` # alsa depencency is triggered by ALSA option in rtmidi turned on
LDFLAGS+=	-pthread

WRKSRC_SUBDIR=	sources

post-extract: # unbundle
	@${RM} -r ${WRKSRC}/lib/_option_qcustomplot ${WRKSRC}/lib/_option_rtmidi ${WRKSRC}/lib/_option_stk

.include <bsd.port.mk>
