PORTNAME=	portrac
PORTVERSION=	0.6
PORTREVISION=	1
CATEGORIES=	ports-mgmt
DISTNAME=       v${PORTVERSION}
MASTER_SITES=	https://github.com/e-soul/portrac/archive/refs/tags/
WRKSRC=         ${WRKDIR}/${PORTNAME}-${PORTVERSION}

MAINTAINER=	Mario.G.Pavlov@gmail.com
COMMENT=	Simple GUI tool for tracking port updates
WWW=		https://portrac.e-soul.org/

LICENSE=	BSD2CLAUSE

USES=		compiler:c++17-lang gl qmake qt:6
USE_GL=		gl
USE_QT=		base

PLIST_FILES=	bin/portrac \
		share/portrac/portrac.png \
		share/portrac/up-to-date.png \
		share/portrac/updates-available.png

do-install:
	${INSTALL_PROGRAM} ${WRKSRC}/portrac ${STAGEDIR}${PREFIX}/bin && \
		${MKDIR} ${STAGEDIR}${DATADIR} && \
		${INSTALL_DATA} ${WRKSRC}/*.png ${STAGEDIR}${DATADIR}

.include <bsd.port.mk>
