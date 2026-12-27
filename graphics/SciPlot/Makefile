PORTNAME=	SciPlot
PORTVERSION=	1.37
DISTVERSIONPREFIX=	v
CATEGORIES=	graphics math

MAINTAINER=	thierry@FreeBSD.org
COMMENT=	Full-featured Xt widget to display 2D data in a graph
WWW=		http://src.gnu-darwin.org/ports/graphics/SciPlot/work/SciPlot-1.36/SciPlot.html

LICENSE=	LGPL-2.0-only

BUILD_DEPENDS=	help2man:misc/help2man
LIB_DEPENDS=	libgraphene-1.0.so:graphics/graphene \
		libvulkan.so:graphics/vulkan-loader

USES=		autoreconf gmake gnome libtool pkgconfig xorg
USE_GNOME=	cairo gdkpixbuf gtk40
USE_XORG=	xt x11
USE_LDCONFIG=	yes

USE_GITHUB=	yes
GH_ACCOUNT=	barak
GH_PROJECT=	${PORTNAME:tl}

GNU_CONFIGURE=	yes

OPTIONS_DEFINE=	DOCS
DOCSDIR=	${PREFIX}/share/doc/${PORTNAME:tl}

pre-configure-DOCS-off:
	${REINPLACE_CMD} -e 's|^dist_doc_DATA|#dist_doc_DATA|' ${WRKSRC}/Makefile.am

.include <bsd.port.mk>
