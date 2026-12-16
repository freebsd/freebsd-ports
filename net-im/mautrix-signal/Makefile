PORTNAME=	mautrix-signal
DISTVERSIONPREFIX=	v
DISTVERSION=	0.2611.0
CATEGORIES=	net-im

MAINTAINER=	jaap.aarts1@gmail.com
COMMENT=	Matrix-Signal puppeting bridge
WWW=		https://go.mau.fi/mautrix-signal/

LICENSE=	AGPLv3
LICENSE_FILE=	${WRKSRC}/../../LICENSE

BUILD_DEPENDS=	${LOCALBASE}/lib/libsignal_ffi.a:net-im/libsignal
LIB_DEPENDS=	libolm.so:security/olm

USES=		go:modules
USE_RC_SUBR=	mautrix_signal
USE_GCC=	yes

GO_MODULE=	go.mau.fi/mautrix-signal
GO_BUILDFLAGS=	-ldflags="\
		-s -w \
		-X main.Tag=${DISTVERSION} \
		-X main.Commit=${MAUTRIXVERSION} \
		-X 'main.BuildTime=${BUILD_DATE}' \
		-X 'maunium.net/go/mautrix.GoModVersion=${MAUTRIXVERSION}' \
		-extldflags '-lc++'"

WRKSRC_SUBDIR=	cmd/${PORTNAME}

BUILD_DATE=	$$(date -Iseconds)
MAUTRIXVERSION=	v0.26.11

post-install:
	${MKDIR} ${STAGEDIR}/${ETCDIR}
	${MKDIR} ${STAGEDIR}/var/log/mautrix-signal

.include <bsd.port.mk>
