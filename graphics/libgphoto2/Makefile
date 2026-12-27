PORTNAME=	libgphoto2
PORTVERSION=	2.5.33
PORTREVISION=	1
CATEGORIES=	graphics
MASTER_SITES=	SF/gphoto/libgphoto/${PORTVERSION} \
		https://github.com/gphoto/libgphoto2/releases/download/v${PORTVERSION}/

PATCH_SITES=	https://github.com/gphoto/libgphoto2/commit/
PATCHFILES=	58dbf1f4007e7e7e40ab1f99c7144fe6c4e92621.patch:-p1

MAINTAINER=	danfe@FreeBSD.org
COMMENT=	Universal digital camera control library
WWW=		http://www.gphoto.org/proj/libgphoto2/

LICENSE=	LGPL21+
LICENSE_FILE=	${WRKSRC}/COPYING

LIB_DEPENDS=	libltdl.so:devel/libltdl

USES=		gnome libtool pathfix pkgconfig tar:xz
GNU_CONFIGURE=	yes
USE_GNOME=	libxml2
USE_LDCONFIG=	yes
INSTALL_TARGET=	install-strip
TEST_TARGET=	check
PATHFIX_MAKEFILEIN=	Makefile.in \
			configure \
			libgphoto2_port/Makefile.in \
			libgphoto2_port/configure

PLIST_SUB=	VERSION=${PORTVERSION} VERSION_PORT=0.12.2

OPTIONS_DEFINE=	CURL DOCS GD JPEG LIBEXIF NLS OUTDATED
OPTIONS_DEFAULT=	CURL GD JPEG LIBEXIF
OPTIONS_SUB=	yes

CURL_DESC=	Lumix WiFi support via cURL
CURL_LIB_DEPENDS=	libcurl.so:ftp/curl
CURL_CONFIGURE_OFF=	--with-libcurl=no

GD_DESC=	libGD conversion support
GD_LIB_DEPENDS=		libgd.so:graphics/gd
GD_CONFIGURE_OFF=	--with-gdlib=no

JPEG_DESC=	JPEG image mangling support
JPEG_USES=		jpeg
JPEG_CONFIGURE_OFF=	--without-jpeg

LIBEXIF_LIB_DEPENDS=	libexif.so:graphics/libexif
LIBEXIF_CONFIGURE_OFF=	--with-libexif=no

NLS_USES=		gettext
NLS_CONFIGURE_OFF=	--disable-nls

OUTDATED_DESC=	Support for very old cameras
OUTDATED_CONFIGURE_ON=	--with-camlibs=standard,outdated

post-patch:
.for i in configure libgphoto2_port/configure
	@${REINPLACE_CMD} -e \
		'/FLAGS/s|-g *|| ; \
		 /grep -i linux/s|; fi ; then|; else false&|' \
		${WRKSRC}/${i}
.endfor
	@${REINPLACE_CMD} -e \
		'/^doc_DATA/s|COPYING||' \
		${WRKSRC}/Makefile.in

.include <bsd.port.mk>
