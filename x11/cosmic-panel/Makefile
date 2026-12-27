PORTNAME=	cosmic-panel
DISTVERSIONPREFIX=	epoch-
DISTVERSION=	1.12.0
CATEGORIES=	x11

PATCH_SITES=	https://github.com/pop-os/cosmic-panel/commit/
PATCHFILES=	5ed91ce2741f1248609c2528e8cde279195db48c.patch:-p1 \
		ab98bf6f084a7a6beee7bb811931a28d116a6e38.patch:-p1 \
		5e11c9629f61dffadfa7882c154ae3c7da2f430d.patch:-p1

MAINTAINER=	jo.sh@tutanota.com
COMMENT=	COSMIC applet for creating panels and docks
WWW=		https://github.com/pop-os/cosmic-panel

LICENSE=	GPL-3.0-only
LICENSE_FILE=	${WRKSRC}/LICENSE.md

LIB_DEPENDS=	libwayland-client.so:graphics/wayland \
		libxkbcommon.so:x11/libxkbcommon

USES=		cargo gl pkgconfig
USE_GITHUB=	yes
GH_ACCOUNT=	pop-os
GH_TUPLE=	pop-os:iced:115018bfb53b32dd0088a4b948231f636b8f5f99:iced/../${WRKSRC_crate_libcosmic:T}/iced
USE_GL=		egl gbm

CARGO_INSTALL_PATH=	cosmic-panel-bin

post-install:
	@${MKDIR} ${STAGEDIR}${PREFIX}/share/cosmic
	@(cd ${WRKSRC}/data/default_schema && \
		${COPYTREE_SHARE} . ${STAGEDIR}${PREFIX}/share/cosmic)

.include <bsd.port.mk>
