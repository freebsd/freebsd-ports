PORTNAME=	gnome-online-accounts
PORTVERSION=	3.54.11
CATEGORIES=	net
MASTER_SITES=	GNOME
DIST_SUBDIR=	gnome

MAINTAINER=	gnome@FreeBSD.org
COMMENT=	Interface provider to access the user's online accounts
WWW=		https://gnome.pages.gitlab.gnome.org/gnome-online-accounts/

LICENSE=	LGPL20+
LICENSE_FILE=	${WRKSRC}/COPYING

BUILD_DEPENDS=	docbook-xsl>=0:textproc/docbook-xsl
LIB_DEPENDS=	libjson-glib-1.0.so:devel/json-glib \
		libsecret-1.so:security/libsecret \
		libsoup-3.0.so:devel/libsoup3 \
		librest-1.0.so:net/librest1

USES=		compiler:c++11-lib cpe desktop-file-utils gettext-tools gnome \
		localbase meson pkgconfig tar:xz vala:build
USE_GNOME=	glib20 gtk40 introspection:build libadwaita libxml2 \
		libxslt:build
CPE_VENDOR=	gnome
CPE_PRODUCT=	gnome_online_accounts
GLIB_SCHEMAS=	org.gnome.online-accounts.gschema.xml

USE_LDCONFIG=	yes

MESON_ARGS+=	-Dexchange=true \
		-Dkerberos=false \
		-Dwindows_live=true \
		-Dms_graph=false \
		-Ddocumentation=false

.include <bsd.port.mk>
