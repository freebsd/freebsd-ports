PORTNAME=	shotcut
DISTVERSION=	26.11.15
CATEGORIES=	multimedia
MASTER_SITES=	https://github.com/mltframework/${PORTNAME}/releases/download/v${DISTVERSION}/
PKGNAMESUFFIX=	-qt6
DISTNAME=	${PORTNAME}-src-${DISTVERSION}

MAINTAINER=	jhale@FreeBSD.org
COMMENT=	Free, open source, cross-platform video editor
WWW=		https://shotcut.org/

LICENSE=	GPL-3.0-or-later
LICENSE_FILE=	${WRKSRC}/COPYING

BUILD_DEPENDS=	${LOCALBASE}/include/vulkan/vulkan.h:graphics/vulkan-headers
LIB_DEPENDS=	libfftw3.so:math/fftw3 \
		libxkbcommon.so:x11/libxkbcommon
RUN_DEPENDS=	ffmpeg:multimedia/ffmpeg \
		${LOCALBASE}/lib/libjack.so:audio/jack

USES=		cmake compiler:c++17-lang cpe desktop-file-utils gl mlt:7 \
		pkgconfig qt:6 sdl shared-mime-info tar:txz xorg
CPE_VENDOR=	meltytech
USE_GL=		opengl
USE_QT=		base charts declarative multimedia websockets \
		tools:build
USE_SDL=	sdl2
USE_XORG=	x11

# Disable upgrade notifications for the ports ecosystem.
CXXFLAGS+=	-DSHOTCUT_NOUPGRADE

CONFLICTS=	shotcut

EXTRACT_AFTER_ARGS=	--include src/${PORTNAME} \
			--no-same-owner --no-same-permissions

WRKSRC=		${WRKDIR}/src
WRKSRC_SUBDIR=	${PORTNAME}

OPTIONS_DEFINE=	FREI0R LADSPA
OPTIONS_DEFAULT=FREI0R LADSPA

FREI0R_RUN_DEPENDS=	frei0r-plugins>=0:graphics/frei0r-plugins

LADSPA_RUN_DEPENDS=	swhplugins>=0:audio/swhplugins

.include <bsd.port.mk>
