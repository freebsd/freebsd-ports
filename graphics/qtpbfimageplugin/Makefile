PORTNAME=	qtpbfimageplugin
PORTVERSION=	5.2
CATEGORIES=	graphics

MAINTAINER=	sikmir@gmail.com
COMMENT=	Qt image plugin for displaying Mapbox vector tiles
WWW=		https://github.com/tumic0/QtPBFImagePlugin

LICENSE=	LGPL3
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		compiler:c++17-lang gl qmake qt:6
USE_GL=		gl
USE_QT=		base
USE_LDCONFIG=	${PREFIX}/${QT_LIBDIR_REL}

USE_GITHUB=	yes
GH_ACCOUNT=	tumic0
GH_PROJECT=	QtPBFImagePlugin

PLIST_FILES=	${QT_PLUGINDIR}/imageformats/libpbf.so

.include <bsd.port.mk>
