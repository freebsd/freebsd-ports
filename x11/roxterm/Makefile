PORTNAME=	roxterm
DISTVERSION=	3.18.4
CATEGORIES=	x11

MAINTAINER=	eduardo@FreeBSD.org
COMMENT=	GTK terminal emulator with tabs
WWW=		https://github.com/realh/roxterm

LICENSE=	GPLv2+
LICENSE_FILE=	${WRKSRC}/COPYING

BUILD_DEPENDS=	docbook-xsl>0:textproc/docbook-xsl
LIB_DEPENDS=	libdbus-1.so:devel/dbus \
		libdbus-glib-1.so:devel/dbus-glib \
		libpcre2-8.so:devel/pcre2

USES=		cmake gettext-runtime gettext-tools:build gnome pkgconfig
USE_GITHUB=	yes
GH_ACCOUNT=	realh
USE_GNOME=	cairo gtk30 vte3 libxslt:build librsvg2:run

OPTIONS_DEFINE=	DOCS

# version.sh needs bash; the release tarball already ships release_version
post-patch:
	@${REINPLACE_CMD} -e 's|$${PROJECT_SOURCE_DIR}/version.sh|${ECHO_CMD} -n ${DISTVERSION}|' \
		${WRKSRC}/CMakeLists.txt

.include <bsd.port.mk>
