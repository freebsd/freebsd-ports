PORTNAME=	posterazor
DISTVERSION=	1.9.7
PORTREVISION=	2
DISTVERSIONPREFIX=	v
CATEGORIES=	print graphics

MAINTAINER=	ehaupt@FreeBSD.org
COMMENT=	Cuts an image into pieces which can be printed out as a poster
WWW=		https://github.com/aportale/posterazor

LICENSE=	GPL-3.0-only
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		compiler:c++17-lang dos2unix gl localbase:ldflags qmake qt:6
USE_GITHUB=	yes
GH_ACCOUNT=	aportale
GH_TAGNAME=	e300115
USE_GL=		gl opengl
USE_QT=		base

QMAKE_SOURCE_PATH=	${WRKSRC}/src/posterazor.pro

DESKTOP_ENTRIES=	"PosteRazor" \
			"Make your own poster!" \
			"${PREFIX}/share/pixmaps/posterazor.png" \
			"posterazor" \
			"Application;Graphics;" \
			""

PLIST_FILES=	bin/posterazor \
		share/pixmaps/posterazor.png

do-install:
	${INSTALL_PROGRAM} ${WRKSRC}/PosteRazor \
		${STAGEDIR}${PREFIX}/bin/${PORTNAME}
	${INSTALL_DATA} ${WRKSRC}/src/${PORTNAME}.png \
		${STAGEDIR}${PREFIX}/share/pixmaps/

.include <bsd.port.mk>
