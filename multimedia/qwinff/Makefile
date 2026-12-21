PORTNAME=	qwinff
DISTVERSIONPREFIX=	v
DISTVERSION=	0.2.1-22
DISTVERSIONSUFFIX=	-g17e987e
PORTREVISION=	3
CATEGORIES=	multimedia

MAINTAINER=	ehaupt@FreeBSD.org
COMMENT=	Qt GUI frontend for FFmpeg
WWW=		https://qwinff.github.io/

LICENSE=	GPL-3.0-only
LICENSE_FILE=	${WRKSRC}/COPYING.txt

RUN_DEPENDS=	ffmpeg:multimedia/ffmpeg \
		sox:audio/sox

USES=		cmake:noninja compiler:c++17-lang gl qt:6
USE_GITHUB=	yes
USE_GL=		gl opengl
USE_QT=		5compat base tools:build

post-patch:
	@${REINPLACE_CMD} -e "s|%%DATADIR%%|${DATADIR}|" \
		${WRKSRC}/src/main.cpp ${WRKSRC}/src/services/paths.cpp \
		${WRKSRC}/src/ui/mainwindow.cpp

.include <bsd.port.mk>
