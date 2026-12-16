PORTNAME=	lasem
DISTVERSION=	0.6.0
CATEGORIES=	textproc gnome
MASTER_SITES=	https://github.com/LasemProject/lasem/releases/download/${DISTVERSION}/
DIST_SUBDIR=	gnome

MAINTAINER=	eduardo@FreeBSD.org
COMMENT=	SVG/Mathml renderer and editor
WWW=		https://wiki.gnome.org/Projects/Lasem

LICENSE=	GPLv2

RUN_DEPENDS=	stixfonts>0:x11-fonts/stix-fonts
TEST_DEPENDS=	librsvg2-rust>0:graphics/librsvg2-rust

USES=		bison gettext gnome localbase meson pkgconfig tar:xz
USE_GNOME=	cairo gdkpixbuf glib20 libxml2 pango introspection:build

MESON_ARGS=	-Ddocumentation=disabled \
		-Dintrospection=enabled \
		-Dviewer=disabled

PORTDOCS=	COPYING NEWS.md README.md
OPTIONS_DEFINE=	DOCS

post-install-DOCS-on:
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
	${INSTALL_DATA} ${PORTDOCS:S|^|${WRKSRC}/|} ${STAGEDIR}${DOCSDIR}

.include <bsd.port.mk>
