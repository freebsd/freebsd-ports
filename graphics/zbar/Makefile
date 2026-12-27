PORTNAME=	zbar
DISTVERSION=	0.23.95
CATEGORIES=	graphics
MASTER_SITES=	https://linuxtv.org/downloads/zbar/

MAINTAINER=	dev2@heesakkers.info
COMMENT=	ZBar barcode reader
WWW=		https://github.com/mchehab/zbar/

LICENSE=	LGPL21

USES=		cpe iconv localbase:ldflags meson pkgconfig
CPE_VENDOR=	zbar_project
USE_LDCONFIG=	yes

MESON_ARGS=	-Dbuild_tests=false \
		-Dcodes=ean,databar,code128,code93,code39,codabar,i25,qrcode,sqcode,pdf417 \
		-Ddbusconfdir=${PREFIX}/etc \
		-Ddefault_library=shared \
		-Ddirectshow=false \
		-Ddocdir=${DOCSDIR} \
		-Dgtk=no \
		-Djava=disabled \
		-Dlibrary_type=shared \
		-Dnpapi=disabled \
		-Dpthread=true \
		-Dpython=no \
		-Dstatic_executables=false \
		-Dstatic_qt=false

OPTIONS_DEFINE=		DBUS DOCS GIR JPEG NLS QT6 V4L X11
OPTIONS_DEFAULT=	IMAGEMAGICK JPEG NLS X11
OPTIONS_RADIO=		GTK MAGICK
OPTIONS_RADIO_MAGICK=	GRAPHICSMAGICK IMAGEMAGICK
OPTIONS_RADIO_GTK=	GTK2 GTK3
OPTIONS_SUB=		yes

DBUS_DESC=		D-Bus device/event notification support
GIR_DESC=		GObject Introspection (requires GTK2 or GTK3)
GRAPHICSMAGICK_DESC=	GraphicsMagick image processing support
GTK_DESC=		GTK support
GTK_NONE_DESC=		Build without GTK support
IMAGEMAGICK_DESC=	ImageMagick image processing support
MAGICK_DESC=		*Magick image processing support
QT6_DESC=		Qt6 widget support (experimental upstream)
V4L_DESC=		Build zbarcam video scanner (V4L2)

DBUS_LIB_DEPENDS=	libdbus-1.so:devel/dbus
DBUS_MESON_ENABLED=	dbus

DOCS_BUILD_DEPENDS=	xmlto:textproc/xmlto
DOCS_MESON_TRUE=	doc

GIR_USES=	gnome
GIR_USE=	GNOME=introspection:build
GIR_MESON_TRUE=	gir

GTK2_LIB_DEPENDS=	libfontconfig.so:x11-fonts/fontconfig \
			libfreetype.so:print/freetype2
GTK2_USES=		gettext-runtime gnome
GTK2_USE=		GNOME=atk,cairo,gdkpixbuf,glib20,gtk20,pango
GTK2_MESON_ON=		-Dgtk=gtk2

GTK3_USES=	gettext-runtime gnome
GTK3_USE=	GNOME=atk,cairo,gdkpixbuf,glib20,gtk30,pango
GTK3_MESON_ON=	-Dgtk=gtk3

GRAPHICSMAGICK_LIB_DEPENDS=	libGraphicsMagickWand.so:graphics/GraphicsMagick
# Upstream always ties image scanning to the ImageMagick feature, even for GraphicsMagick.
GRAPHICSMAGICK_MESON_ON=	-Dgraphicsmagick=enabled -Dimagemagick=enabled

IMAGEMAGICK_USES=	magick
IMAGEMAGICK_MESON_ON=	-Dgraphicsmagick=disabled -Dimagemagick=enabled

JPEG_USES=		jpeg
JPEG_MESON_ENABLED=	jpeg

NLS_USES=		gettext-runtime gettext-tools
NLS_MESON_ENABLED=	nls

QT6_IMPLIES=		X11
QT6_USES=		cmake:indirect qt:6
QT6_USE=		QT=base
QT6_CONFIGURE_ENV=	CMAKE_PREFIX_PATH=${LOCALBASE}
QT6_MESON_TRUE=		qt qt6

V4L_BUILD_DEPENDS=	v4l_compat>0:multimedia/v4l_compat
V4L_LIB_DEPENDS=	libv4l2.so:multimedia/libv4l
V4L_MESON_TRUE=		video

X11_USES=		xorg
X11_USE=		XORG=ice,sm,x11,xau,xcb,xdmcp,xext,xv
X11_MESON_ENABLED=	x11 xshm xv

.include <bsd.port.mk>
