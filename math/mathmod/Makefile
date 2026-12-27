PORTNAME=	MathMod
PORTVERSION=	13.0
PORTREVISION=	1
CATEGORIES=	math graphics

MAINTAINER=	thierry@FreeBSD.org
COMMENT=	Mathematical modeling software
WWW=		https://sourceforge.net/projects/mathmod/

LICENSE=	GPL-2.0-only
LICENSE_FILE=	${WRKSRC}/Licence.txt

USE_GITHUB=	yes
GH_ACCOUNT=	parisolab
GH_PROJECT=	${PORTNAME:tl}

USES=		dos2unix gl qmake qt:6
USE_GL=		gl
USE_QT=		base

PLIST_FILES=	bin/${PORTNAME}

.include <bsd.port.mk>
