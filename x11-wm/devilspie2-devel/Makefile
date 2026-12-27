PORTNAME=	devilspie2
PORTVERSION=	0.46.20261211
PORTREVISION=	1
CATEGORIES=	x11-wm
PKGNAMESUFFIX=	-devel

MAINTAINER=	dtxdf@FreeBSD.org
COMMENT=	Window manipulation tool
WWW=		https://www.nongnu.org/devilspie2/

LICENSE=	GPLv3+
LICENSE_FILE=	${WRKSRC}/COPYING

LIB_DEPENDS=	libwnck-3.so:x11-toolkits/libwnck3

USES=		gettext gmake gnome lua:54 pkgconfig tar:xz xorg
USE_GITHUB=	yes
GH_ACCOUNT=	dsalt
GH_TAGNAME=	9502e77a14f52f909df5fa76241bf7012feaf24a
USE_GNOME=	glib20 gtk30 intltool
USE_XORG=	x11 xinerama
MAKE_ENV+=	"PKG_CONFIG_PATH=${LOCALBASE}/libdata/pkgconfig"
CPPFLAGS+=	-I${LOCALBASE}/include -I${LOCALBASE}/include/glib-2.0 \
		-I${LUA_INCDIR}
LIBS+=		-L${LOCALBASE}/lib -lX11 -L${LUA_LIBDIR} -llua-${LUA_VER}

CONFLICTS_INSTALL=	devilspie2

PORTDOCS=	AUTHORS README.md TODO

OPTIONS_DEFINE=		DOCS XRANDR
OPTIONS_DEFAULT=	XRANDR

XRANDR_LIB_DEPENDS=	libXrandr.so:x11/libXrandr
XRANDR_MAKE_ARGS_OFF=	NO_XRANDR=1

post-install:
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
	${INSTALL_DATA} ${PORTDOCS:S|^|${WRKSRC}/|} ${STAGEDIR}${DOCSDIR}

.include <bsd.port.mk>
