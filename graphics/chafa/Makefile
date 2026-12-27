PORTNAME=	chafa
DISTVERSION=	1.18.3
PORTREVISION=	4
CATEGORIES=	graphics
MASTER_SITES=	https://hpjansson.org/chafa/releases/ \
		https://github.com/hpjansson/chafa/releases/download/${PORTVERSION}/

MAINTAINER=	ehaupt@FreeBSD.org
COMMENT=	Character art facsimile generator
WWW=		https://hpjansson.org/chafa/

LICENSE=	LGPL-3.0-or-later MIT Zlib
LICENSE_COMB=	multi
LICENSE_FILE_LGPL-3.0-or-later=	${WRKSRC}/COPYING.LESSER
LICENSE_FILE_MIT=	${WRKSRC}/libnsgif/COPYING
LICENSE_FILE_Zlib=	${WRKSRC}/lodepng/LICENSE

LIB_DEPENDS=	libavif.so:graphics/libavif \
		libfreetype.so:print/freetype2 \
		libheif.so:graphics/libheif \
		libjxl_threads.so:graphics/libjxl \
		libtiff.so:graphics/tiff \
		libwebpdemux.so:graphics/webp

USES=		cpe gettext-runtime gnome jpeg libtool magick:7 tar:xz
CPE_VENDOR=	chafa_project
USE_GNOME=	cairo gdkpixbuf glib20 librsvg2
USE_LDCONFIG=	yes
GNU_CONFIGURE=	yes
CONFIGURE_ARGS=	--with-html-dir=${DOCSDIR}/html

INSTALL_TARGET=	install-strip

OPTIONS_DEFINE=	DOCS

post-install:
	${INSTALL_MAN} ${WRKSRC}/docs/${PORTNAME}.1 \
		${STAGEDIR}${PREFIX}/share/man/man1

.include <bsd.port.mk>
