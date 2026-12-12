PORTNAME=	pdfmixtool
DISTVERSION=	1.2.2
CATEGORIES=	print graphics editors
PKGNAMESUFFIX=	-qt6

MAINTAINER=	dev@submerge.ch
COMMENT=	Application to split, merge, rotate and mix PDF files
WWW=		https://www.scarpetta.eu/pdfmixtool/

LICENSE=	GPLv3
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	vulkan-headers>0:graphics/vulkan-headers
LIB_DEPENDS=	libpoppler-qt6.so:graphics/poppler-qt6 \
		libqpdf.so:print/qpdf

USES=		cmake compiler:c++11-lang desktop-file-utils gl magick pkgconfig qt:6
USE_GITLAB=	yes
GL_ACCOUNT=	scarpetta
GL_TAGNAME=	159bc36650cd0778f047d05590d080c2235f7289
USE_GL=		gl opengl
USE_QT=		base tools:build svg

LDFLAGS+=	-L${LOCALBASE}/lib

.include <bsd.port.mk>
