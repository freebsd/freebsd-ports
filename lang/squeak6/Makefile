PORTNAME=	squeak6
DISTVERSION=	${IMAGE_VERSION}-${IMAGE_BUILD}
CATEGORIES=	lang
MASTER_SITES=	https://files.squeak.org/${IMAGE_VERSION}/${IMAGE_NAME}/:image
DISTFILES=	${IMAGE_NAME}.zip:image
DIST_SUBDIR=	squeak

MAINTAINER=	olgeni@FreeBSD.org
COMMENT=	Squeak Smalltalk 6 programming system with a JIT virtual machine
WWW=		https://www.squeak.org/

LICENSE=	APACHE20 MIT
LICENSE_COMB=	multi

ONLY_FOR_ARCHS=		amd64
ONLY_FOR_ARCHS_REASON=	the JIT virtual machine has only been ported to FreeBSD/amd64

BUILD_DEPENDS=	v4l_compat>=1.0.20120501:multimedia/v4l_compat
LIB_DEPENDS=	libasound.so:audio/alsa-lib \
		libpulse-simple.so:audio/pulseaudio
RUN_DEPENDS=	libv4l>0:multimedia/libv4l

USES=		gmake gnome iconv libtool localbase:ldflags pkgconfig ssl
USE_GITHUB=	yes
GH_ACCOUNT=	OpenSmalltalk
GH_PROJECT=	opensmalltalk-vm
GH_TAGNAME=	202606270913
USE_GNOME=	cairo glib20 pango

IMAGE_VERSION=	6.1
IMAGE_BUILD=	23976
IMAGE_NAME=	Squeak${IMAGE_VERSION}-${IMAGE_BUILD}-64bit
SQUEAK_SRC=	SqueakV60.sources
# Must match the VM_VERSION and Rev that getversion.c reports
VM_VERSION=	5.0
SQUEAK_LIB_DIR=	${VM_VERSION}-${GH_TAGNAME}-64bit

GNU_CONFIGURE=		yes
CONFIGURE_SCRIPT=	platforms/unix/config/configure
CONFIGURE_ARGS=		--disable-dynamicopenssl \
			--disable-epoll \
			--with-src=src/spur64.cog \
			--with-vmversion=${VM_VERSION} \
			--without-libtls \
			--without-npsqueak \
			--without-vm-display-fbdev
# Do not pick up optional headers and libraries that happen to be installed.
# The joystick plugin only knows about /dev/input/by-id, which is Linux udev.
CONFIGURE_ENV=		ac_cv_header_linux_input_h=no \
			ac_cv_header_sndio_h=no \
			ac_cv_header_uuid_uuid_h=no \
			ac_cv_search_uuid_generate=no
CONFIGURE_OUTSOURCE=	yes

CFLAGS+=	-DNDEBUG -DDEBUGVM=0 -DCOGMTVM=0

SUB_FILES=	inisqueak6 pkg-message squeak6
SUB_LIST=	IMAGE_NAME=${IMAGE_NAME} \
		SQUEAK_LIB_DIR=${SQUEAK_LIB_DIR} \
		SQUEAK_SRC=${SQUEAK_SRC}
PLIST_SUB=	${SUB_LIST:NPREFIX=*:NLOCALBASE=*}

OPTIONS_DEFINE=		X11
OPTIONS_DEFAULT=	X11
OPTIONS_SUB=		yes

# The NAS client library needs X11 libraries too
X11_LIB_DEPENDS=	libaudio.so:audio/nas
X11_USES=		gl xorg
X11_USE=		GL=gl \
			XORG=ice,sm,x11,xext,xrandr,xrender
X11_CONFIGURE_WITH=	gl x
X11_CONFIGURE_ENV_OFF=	ac_cv_header_audio_audiolib_h=no \
			ac_cv_lib_X11_XOpenDisplay=no

post-patch:
	@${REINPLACE_CMD} -e 's|/usr/bin/pkg-config|${LOCALBASE}/bin/pkg-config|' \
		-e '/^imgdir=/s|/squeak|/squeak6|' \
		${WRKSRC}/platforms/unix/config/configure
	@${REINPLACE_CMD} -E -e 's/^(\.B (ini)?squeak)$$/\16/' \
		-e 's/^squeak, inisqueak /squeak6, inisqueak6 /' \
		${WRKSRC}/platforms/unix/doc/squeak.1
	@${REINPLACE_CMD} -e 's|/dev/ttyS0|/dev/ttyU0|' \
		${WRKSRC}/platforms/unix/plugins/SerialPlugin/sqUnixSerial.c
	@${REINPLACE_CMD} \
		-e 's|"$$Rev$$"|"$$Rev: ${GH_TAGNAME} $$"|' \
		-e 's|"$$Date$$"|"$$Date: ${GH_TAGNAME:C/(....)(..)(..)(..)(..)/\1-\2-\3 \4:\5/} $$"|' \
		-e 's|"$$CommitHash$$"|"$$CommitHash: unknown $$"|' \
		-e 's|"$$URL$$"|"$$URL: https://github.com/${GH_ACCOUNT}/${GH_PROJECT} $$"|' \
		${WRKSRC}/platforms/Cross/vm/sqSCCSVersion.h \
		${WRKSRC}/platforms/Cross/plugins/sqPluginsSCCSVersion.h

# Uses functions from vm-display-X11, but configure does not disable it
post-patch-X11-off:
	@${REINPLACE_CMD} -e '/^ImmX11Plugin/d' \
		${WRKSRC}/building/linux64x64/squeak.cog.spur/plugins.ext

pre-configure:
	@${MKDIR} ${CONFIGURE_WRKSRC}
	${CP} ${WRKSRC}/building/linux64x64/squeak.cog.spur/plugins.int \
		${WRKSRC}/building/linux64x64/squeak.cog.spur/plugins.ext \
		${CONFIGURE_WRKSRC}

do-install:
	${MKDIR} ${STAGEDIR}${PREFIX}/lib/squeak6/${SQUEAK_LIB_DIR}
	${INSTALL_PROGRAM} ${BUILD_WRKSRC}/squeak \
		${STAGEDIR}${PREFIX}/lib/squeak6/${SQUEAK_LIB_DIR}
	${INSTALL_LIB} ${BUILD_WRKSRC}/*/.libs/*.so \
		${STAGEDIR}${PREFIX}/lib/squeak6/${SQUEAK_LIB_DIR}
	${INSTALL_SCRIPT} ${WRKDIR}/inisqueak6 ${WRKDIR}/squeak6 \
		${STAGEDIR}${PREFIX}/bin
	${INSTALL_MAN} ${BUILD_WRKSRC}/squeak.1 \
		${STAGEDIR}${PREFIX}/share/man/man1/squeak6.1
	${INSTALL_DATA} ${WRKDIR}/${IMAGE_NAME}.image \
		${WRKDIR}/${IMAGE_NAME}.changes \
		${WRKDIR}/${SQUEAK_SRC} \
		${STAGEDIR}${PREFIX}/lib/squeak6

.include <bsd.port.mk>
