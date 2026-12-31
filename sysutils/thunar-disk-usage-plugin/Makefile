PORTNAME=	thunar-disk-usage-plugin
PORTVERSION=	0.1.0
CATEGORIES=	sysutils xfce
MASTER_SITES=	XFCE/thunar-plugins
DIST_SUBDIR=	xfce4

MAINTAINER=	xfce@FreeBSD.org
COMMENT=	Disk usage plugin for Thunar
WWW=		https://gitlab.xfce.org/thunar-plugins/thunar-disk-usage-plugin

LICENSE=	GPL-2.0-or-later
LICENSE_FILE=	${WRKSRC}/COPYING

USES=		compiler:c11 gettext-tools gnome localbase:ldflags meson \
		pkgconfig tar:xz xfce
USE_GNOME=	glib20 gtk30
USE_XFCE=	thunar

OPTIONS_DEFINE=	NLS
OPTIONS_SUB=	yes

NLS_USES=	gettext-runtime

post-patch-NLS-off:
	@${REINPLACE_CMD} -e "/^subdir('po')/d" ${WRKSRC}/meson.build

.include <bsd.port.mk>
