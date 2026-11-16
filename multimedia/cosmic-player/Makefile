PORTNAME=	cosmic-player
DISTVERSIONPREFIX=	epoch-
DISTVERSION=	1.12.0
CATEGORIES=	multimedia

MAINTAINER=	jo.sh@tutanota.com
COMMENT=	Media player for the COSMIC desktop environment
WWW=		https://github.com/pop-os/cosmic-player

LICENSE=	GPL-3.0-only
LICENSE_FILE=	${WRKSRC}/LICENSE

LIB_DEPENDS=	libwayland-client.so:graphics/wayland \
		libxkbcommon.so:x11/libxkbcommon

USES=		cargo desktop-file-utils gl gstreamer pkgconfig
USE_GITHUB=	yes
GH_ACCOUNT=	pop-os
GH_TUPLE=	pop-os:iced:115018bfb53b32dd0088a4b948231f636b8f5f99:iced/../${WRKSRC_crate_libcosmic:T}/iced
USE_GL=		egl
USE_GSTREAMER=	good

post-install:
	@${MKDIR} \
		${STAGEDIR}${PREFIX}/share/applications \
		${STAGEDIR}${PREFIX}/share/metainfo \
		${STAGEDIR}${PREFIX}/share/thumbnailers
	${INSTALL_DATA} \
		${WRKSRC}/target/xdgen/com.system76.CosmicPlayer.desktop \
		${STAGEDIR}${PREFIX}/share/applications
	${INSTALL_DATA} \
		${WRKSRC}/target/xdgen/com.system76.CosmicPlayer.metainfo.xml \
		${STAGEDIR}${PREFIX}/share/metainfo
	${INSTALL_DATA} \
		${WRKSRC}/res/com.system76.CosmicPlayer.thumbnailer \
		${STAGEDIR}${PREFIX}/share/thumbnailers
.for size in 16x16 24x24 32x32 48x48 64x64 128x128 256x256
	@${MKDIR} ${STAGEDIR}${PREFIX}/share/icons/hicolor/${size}/apps
	${INSTALL_DATA} \
		${WRKSRC}/res/icons/hicolor/${size}/apps/com.system76.CosmicPlayer.svg \
		${STAGEDIR}${PREFIX}/share/icons/hicolor/${size}/apps
.endfor

.include <bsd.port.mk>
