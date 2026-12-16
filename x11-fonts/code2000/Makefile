PORTNAME=	code2000
PORTVERSION=	1.171
PORTREVISION=	3
CATEGORIES=	x11-fonts
MASTER_SITES=	LOCAL/thierry/${DIST_SUBDIR}
DISTFILES=	${PORTNAME:tu}${EXTRACT_SUFX:tu}
DIST_SUBDIR=	${PORTNAME}-${PORTVERSION}

MAINTAINER=	thierry@FreeBSD.org
COMMENT=	Shareware demo Unicode TrueType font
WWW=		https://en.wikipedia.org/wiki/Code2000

LICENSE=	Shareware
LICENSE_NAME=	Demo-Shareware
LICENSE_FILE=	${WRKSRC}/code2000.html
LICENSE_PERMS=	dist-mirror dist-sell pkg-mirror pkg-sell auto-accept

USES=		fonts zip

SUB_FILES=	pkg-message

NO_BUILD=	yes
NO_ARCH=	yes

post-extract:
	${MKDIR} ${WRKSRC}
	${MV} ${WRKDIR}/CODE2000.TTF ${WRKSRC}/${FONTNAME}.ttf
	${MV} ${WRKDIR}/CODE2000.HTM ${WRKSRC}/${FONTNAME}.html

do-install:
	${MKDIR} ${STAGEDIR}${FONTSDIR}
	${INSTALL_DATA} ${WRKSRC}/* ${STAGEDIR}${FONTSDIR}

.include <bsd.port.mk>
