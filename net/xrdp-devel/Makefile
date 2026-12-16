PORTNAME=	xrdp
DISTVERSIONPREFIX=	v
DISTVERSION=	0.10.80.b20261209
PORTEPOCH=	1
CATEGORIES=	net
PKGNAMESUFFIX=	-devel
DIST_SUBDIR?=	${PORTNAME}

PATCH_SITES=	https://github.com/${GH_ACCOUNT}/${PORTNAME}/commit/

MAINTAINER=	meta@FreeBSD.org
COMMENT=	Open source Remote Desktop Protocol (RDP) server (development version)
WWW=		https://www.xrdp.org/

LICENSE=	APACHE20
LICENSE_FILE=	${WRKSRC}/COPYING

BUILD_DEPENDS=	${LOCALBASE}/bin/nasm:devel/nasm
LIB_DEPENDS=	libImlib2.so:graphics/imlib2
RUN_DEPENDS=	xterm:x11/xterm

USES=		autoreconf:build compiler:c11 cpe jpeg libtool localbase \
		pkgconfig ssl xorg
CPE_VENDOR=	neutrinolabs
USE_GITHUB=	yes
GH_ACCOUNT=	neutrinolabs
GH_TAGNAME=	2ffb909
GH_TUPLE=	neutrinolabs:librfxcodec:0badc06:librfxcodec/librfxcodec \
		neutrinolabs:libpainter:19e7099:libpainter/libpainter
USE_LDCONFIG=	${PREFIX}/lib/xrdp
USE_XORG=	ice pixman sm x11 xfixes xkbfile xrandr

GNU_CONFIGURE=	yes
GNU_CONFIGURE_MANPREFIX=	${PREFIX}/share
CONFIGURE_ARGS=	--enable-imlib2 \
		--enable-jpeg \
		--enable-painter \
		--enable-pam-config=freebsd \
		--enable-pixman \
		--enable-rfxcodec \
		--enable-strict-locations \
		--enable-vsock \
		--localstatedir=/var \
		--with-sysconfsubdir=${PORTNAME}${PKGNAMESUFFIX} \
		--with-pkgconfigdir=${LOCALBASE}/libdata/pkgconfig

INSTALL_TARGET=	install-strip
LDFLAGS+=	-lssl
CONFLICTS=	xrdp
ETCDIR=		${PREFIX}/etc/${PORTNAME}${PKGNAMESUFFIX}
SUB_FILES=	pkg-message
SUB_LIST=	OPENSSLBASE=${OPENSSLBASE}

OPTIONS_DEFINE=			DEBUG FUSE IPV6
OPTIONS_DEFAULT=		FDKAAC OPENH264 OPUS X264
OPTIONS_GROUP=			AUDIO_CODEC VIDEO_CODEC
OPTIONS_GROUP_AUDIO_CODEC=	FDKAAC MP3LAME OPUS
OPTIONS_GROUP_VIDEO_CODEC=	OPENH264 X264
FDKAAC_DESC=			Enable Fraunhofer FDK AAC for audio redirection
FUSE_DESC=			Enable drive redirection via FUSE (experimental)
MP3LAME_DESC=			Enable MP3 Lame for audio redirection
OPENH264_DESC=			H.264 video codec support via OpenH264
OPUS_DESC=			Enable Opus for audio redirection

DEBUG_CONFIGURE_ENABLE=		devel-debug devel-logging
FDKAAC_LIB_DEPENDS=		libfdk-aac.so:audio/fdk-aac
FDKAAC_CONFIGURE_ENABLE=	fdkaac
FUSE_USES=			fuse:3
FUSE_CONFIGURE_ENABLE=		fuse
IPV6_CONFIGURE_ENABLE=		ipv6
MP3LAME_LIB_DEPENDS=		libmp3lame.so:audio/lame
MP3LAME_CONFIGURE_ENABLE=	mp3lame
OPENH264_LIB_DEPENDS=		libopenh264.so:multimedia/openh264
OPENH264_CONFIGURE_ENABLE=	openh264
OPUS_LIB_DEPENDS=		libopus.so:audio/opus
OPUS_CONFIGURE_ENABLE=		opus
X264_LIB_DEPENDS=		libx264.so:multimedia/libx264
X264_CONFIGURE_ENABLE=		x264

GNU_CONFIGURE_MANPREFIX=	${PREFIX}/share

GROUPS=		_xrdp
USERS=		_xrdp

.include <bsd.port.pre.mk>

.if ${SSL_DEFAULT} == base
# As base OpenSSL doesn't install a .pc file, some flags such as -lcrypto
# cannot be obtained automatically via pkgconfig. When compiled with base
# OpenSSL, it needs to be specified explicitly.
CONFIGURE_ENV+=	OPENSSL_CFLAGS="-I${OPENSSLINC}" \
		OPENSSL_LIBS="-L${OPENSSLLIB} -lcrypto -lssl"
.endif

pre-configure:
	# This version doesn't require GH_TAGNAME override now
	@${REINPLACE_CMD} -e "s|0.10.80|${DISTVERSION}-${GH_TAGNAME}|" ${WRKSRC}/configure.ac
	@cd ${WRKSRC} && ${SETENV} ${CONFIGURE_ENV} ./bootstrap

post-patch:
	${REINPLACE_CMD} -e "s|^param=Xorg|param=${LOCALBASE}/libexec/Xorg|" \
		-e "s|^LogFile=xrdp-sesman\.log|LogFile=xrdp-sesman${PKGNAMESUFFIX}.log|" \
		${WRKSRC}/sesman/sesman.ini.in
	${REINPLACE_CMD} -e "s|^LogFile=xrdp\.log|LogFile=xrdp${PKGNAMESUFFIX}.log|" \
		-e "s|runtime_user=xrdp|runtime_user=_xrdp|" \
		-e "s|runtime_group=xrdp|runtime_group=_xrdp|" \
		${WRKSRC}/xrdp/xrdp.ini.in
	${REINPLACE_CMD} \
		-e "s|SessionSockdirGroup=xrdp|SessionSockdirGroup=_xrdp|" \
		${WRKSRC}/sesman/sesman.ini.in

post-install:
	${INSTALL_SCRIPT} ${FILESDIR}/startwm.sh ${STAGEDIR}${ETCDIR}

post-stage:
	@${RM} ${STAGEDIR}${ETCDIR}/rsakeys.ini
	@${RM} ${STAGEDIR}${ETCDIR}/cert.pem
	@${RM} ${STAGEDIR}${ETCDIR}/key.pem
.for f in sesman.ini startwm.sh reconnectwm.sh xrdp.ini xrdp_keyboard.toml \
	gfx.toml
	@${MV} ${STAGEDIR}${ETCDIR}/$f \
		${STAGEDIR}${ETCDIR}/$f.sample
.endfor

.include <bsd.port.post.mk>
