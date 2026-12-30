PORTNAME=	feh
PORTVERSION=	3.14
CATEGORIES=	graphics
MASTER_SITES=	https://feh.finalrewind.org/

MAINTAINER=	jrm@FreeBSD.org
COMMENT=	Image viewer that utilizes Imlib2
WWW=		https://feh.finalrewind.org/

LICENSE=	MIT OFL11
LICENSE_COMB=	multi
LICENSE_FILE_MIT=	${WRKSRC}/COPYING
LICENSE_FILE_OFL11=	${WRKSRC}/share/fonts/OFL.txt

LIB_DEPENDS=	libImlib2.so:graphics/imlib2 \
		libpng16.so:graphics/png
TEST_DEPENDS=	p5-Test-Command>=0:devel/p5-Test-Command

USES=		cpe desktop-file-utils gmake localbase:ldflags tar:bzip2 xorg
CPE_VENDOR=	feh_project
USE_XORG=	x11 xinerama xt

MAKE_ENV+=	LDFLAGS="${LDFLAGS}" \
		verscmp=0
TEST_TARGET=	test

OPTIONS_DEFINE=		CURL DCRAW DOCS EXAMPLES EXIF WAYLAND XINERAMA
OPTIONS_DEFAULT=	CURL EXIF WAYLAND XINERAMA
OPTIONS_SUB=		yes

DCRAW_DESC=	Use dcraw to display raw file previews
EXIF_DESC=	Support EXIF tags

CURL_LIB_DEPENDS=	libcurl.so:ftp/curl
CURL_MAKE_ENV=		curl=1
CURL_MAKE_ENV_OFF=	curl=0
DCRAW_RUN_DEPENDS=	dcraw:graphics/dcraw
EXAMPLES_MAKE_ARGS=	example_dir=${STAGEDIR}${EXAMPLESDIR}
EXIF_LIB_DEPENDS=	libexif.so:graphics/libexif
EXIF_MAKE_ENV=		exif=1
EXIF_MAKE_ENV_OFF=	exif=0
WAYLAND_BUILD_DEPENDS=	evdev-proto>0:devel/evdev-proto \
			wayland-protocols>=1.32:graphics/wayland-protocols
WAYLAND_LIB_DEPENDS=	libdecor-0.so:x11-toolkits/libdecor \
			libwayland-client.so:graphics/wayland \
			libxkbcommon.so:x11/libxkbcommon
WAYLAND_USES=		pkgconfig
WAYLAND_MAKE_ENV=	wayland=1
WAYLAND_MAKE_ENV_OFF=	wayland=0
XINERAMA_MAKE_ENV=	xinerama=1
XINERAMA_MAKE_ENV_OFF=	xinerama=0

# See https://github.com/derf/feh/issues/845
post-patch:
	@${REINPLACE_CMD} -e 's| -D_POSIX_C_SOURCE=200809L -D_XOPEN_SOURCE=700||' \
		${WRKSRC}/config.mk

post-patch-DOCS-off:
	@${REINPLACE_CMD} -e '/^INSTALL_TARGETS = /s| doc||' \
		${WRKSRC}/config.mk

post-patch-EXAMPLES-off:
	@${REINPLACE_CMD} -e '/^INSTALL_TARGETS = /s| examples||' \
		${WRKSRC}/config.mk

post-install:
	${STRIP_CMD} ${STAGEDIR}${PREFIX}/bin/feh

.include <bsd.port.mk>
