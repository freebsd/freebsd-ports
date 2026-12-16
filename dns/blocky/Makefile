PORTNAME=	blocky
DISTVERSIONPREFIX=	v
DISTVERSION=	0.38.0
CATEGORIES=	dns

MAINTAINER=	daniel.engberg.lists@pyret.net
COMMENT=	Fast and lightweight DNS proxy as ad-blocker
WWW=		https://0xerr0r.github.io/blocky/

LICENSE=	Apache-2.0
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		go:1.27+,modules

USE_RC_SUBR=	blocky

GO_MODULE=	github.com/0xERR0R/blocky
GO_TARGET=	main.go:${PREFIX}/sbin/${PORTNAME}
CGO_ENABLED=	0
GO_LDFLAGS=	-X github.com/0xERR0R/blocky/util.Version=${DISTVERSION} \
		-X github.com/0xERR0R/blocky/util.BuildTime=${HOSTARCH}-portbld-${OPSYS:tl}-${OSREL:R} \
		-X github.com/0xERR0R/blocky/util.Architecture=${ARCH}

SUB_FILES=	pkg-message

PLIST_FILES=	"@sample etc/blocky-config.yml.sample" \
		sbin/blocky

post-install:
	${INSTALL_DATA} ${FILESDIR}/blocky-config.yml.sample ${STAGEDIR}${PREFIX}/etc/blocky-config.yml.sample

.include <bsd.port.mk>
