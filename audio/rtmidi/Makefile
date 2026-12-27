PORTNAME=	rtmidi
DISTVERSION=	6.1.0
CATEGORIES=	audio

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Set of C++ classes that provide a common API for realtime MIDI I/O
WWW=		https://github.com/thestk/rtmidi

LICENSE=	MIT

USES=		cmake:testing compiler:c11
USE_LDCONFIG=	yes

# The ALSA hotplug regression test needs the FreeBSD ALSA sequencer service.
# audio/alsa-seq-server creates /dev/snd/seq, but the service must be started
# manually with 'sudo service alsa_seq_server start' before 'make test'.
TEST_DEPENDS=	alsa-seq-server>0:audio/alsa-seq-server

USE_GITHUB=	yes
GH_ACCOUNT=	thestk

CMAKE_OFF=		RTMIDI_BUILD_TESTING
CMAKE_TESTING_ON=	RTMIDI_BUILD_TESTING

OPTIONS_MULTI=		BACKEND
OPTIONS_MULTI_BACKEND=	ALSA JACK
OPTIONS_DEFAULT=	ALSA JACK

BACKEND_DESC=		MIDI backend(s) to build

ALSA_CMAKE_BOOL=	RTMIDI_API_ALSA
ALSA_LIB_DEPENDS=	libasound.so:audio/alsa-lib

JACK_CMAKE_BOOL=	RTMIDI_API_JACK
JACK_LIB_DEPENDS=	libjack.so:audio/jack

#INSTALL_TARGET=	install-strip

# tests as of 6.1.0: # TOTAL: 4, # PASS: 4, # SKIP: 0, # FAIL: 0

.include <bsd.port.mk>
