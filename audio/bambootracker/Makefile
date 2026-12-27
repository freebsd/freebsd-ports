PORTNAME=	bambootracker
DISTVERSIONPREFIX=	v
DISTVERSION=	0.6.5
PORTREVISION=	3
CATEGORIES=	audio
MASTER_SITES=	https://github.com/BambooTracker/BambooTracker/releases/download/${DISTVERSIONPREFIX}${DISTVERSION}/
DISTNAME=	BambooTracker-src-${DISTVERSIONPREFIX}${DISTVERSION}

PATCH_SITES=	https://github.com/BambooTracker/BambooTracker/commit/
PATCHFILES=	2f767ae71cb2d3729da00fc9a9dd0f9b2ada40f6.patch:-p1 # Fix compatibility with RtMidi 6.1.0: https://github.com/BambooTracker/BambooTracker/pull/566

MAINTAINER=	ehaupt@FreeBSD.org
COMMENT=	Music tracker for the Yamaha YM2608 (OPNA) sound chip
WWW=		https://github.com/rerrahkr/BambooTracker

LICENSE=	GPL-2.0-or-later
LICENSE_FILE=	${WRKSRC}/LICENSE

LIB_DEPENDS=	librtaudio.so:audio/rtaudio \
		librtmidi.so:audio/rtmidi

USES=		compiler:c++17-lang desktop-file-utils gl pkgconfig qmake qt:6 \
		shared-mime-info xorg

USE_GL=		gl
USE_QT=		5compat base tools:build

# Required since:
# https://github.com/BambooTracker/BambooTracker/pull/509
QMAKE_ARGS+=	CONFIG+="no_warnings_are_errors" CONFIG+=system_rtaudio \
		CONFIG+=system_rtmidi

DATADIR=	${PREFIX}/share/BambooTracker
DOCSDIR=	${PREFIX}/share/doc/BambooTracker
EXAMPLESDIR=	${PREFIX}/share/examples/BambooTracker

WRKSRC=		${WRKDIR}/BambooTracker-src-${DISTVERSIONPREFIX}${DISTVERSION}

OPTIONS_DEFINE=		ALSA EXAMPLES JACK NLS PULSEAUDIO
OPTIONS_DEFAULT=	PULSEAUDIO
OPTIONS_SUB=		yes

ALSA_DESC=	ALSA audio architecture support (EXPERIMENTAL)
JACK_DESC=	JACK audio server support (EXPERIMENTAL)

ALSA_LIB_DEPENDS=	libasound.so:audio/alsa-lib
JACK_LIB_DEPENDS=	libjack.so:audio/jack
PULSEAUDIO_LIB_DEPENDS=	libpulse.so:audio/pulseaudio

.include <bsd.port.options.mk>

.if ${PORT_OPTIONS:MALSA}
QMAKE_ARGS+=	CONFIG+="use_alsa"
.endif

.if ${PORT_OPTIONS:MJACK}
QMAKE_ARGS+=	CONFIG+="jack_has_rename" CONFIG+="use_jack"
.endif

.if ${PORT_OPTIONS:MPULSEAUDIO}
QMAKE_ARGS+=	CONFIG+="use_pulse"
.endif

post-install:
	${MKDIR} ${STAGEDIR}${EXAMPLESDIR} ${STAGEDIR}${PREFIX}/share/man/man1
	${MV} ${STAGEDIR}${PREFIX}/share/BambooTracker/demos/* ${STAGEDIR}${EXAMPLESDIR}/
	${MV} ${STAGEDIR}${PREFIX}/share/man/en/man1/BambooTracker.1 ${STAGEDIR}${PREFIX}/share/man/man1/
	${RMDIR} ${STAGEDIR}${PREFIX}/share/BambooTracker/demos
	${RMDIR} ${STAGEDIR}${PREFIX}/share/man/en/man1
	${RMDIR} ${STAGEDIR}${PREFIX}/share/man/en

# maintainer targets
try-latest: clean extract
	@${RM} -rf ${WRKSRC}
	@git clone --recurse-submodules https://github.com/BambooTracker/BambooTracker.git ${WRKSRC}

.include <bsd.port.mk>
