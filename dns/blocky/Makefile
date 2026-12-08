PORTNAME=	blocky
DISTVERSIONPREFIX=	v
DISTVERSION=	0.37.0
PORTREVISION=	1
CATEGORIES=	dns

MAINTAINER=	daniel.engberg.lists@pyret.net
COMMENT=	Fast and lightweight DNS proxy as ad-blocker
WWW=		https://0xerr0r.github.io/blocky/

LICENSE=	APACHE20
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		go:1.27+,modules

USE_RC_SUBR=	blocky

GO_MODULE=	github.com/0xERR0R/blocky
GO_TARGET=	main.go:${PREFIX}/sbin/${PORTNAME}
GO_LDFLAGS=	-X github.com/0xERR0R/blocky/util.Version=${DISTVERSION} \
		-X github.com/0xERR0R/blocky/util.BuildTime=${HOSTARCH}-portbld-${OPSYS:tl}-${OSREL:R} \
		-X github.com/0xERR0R/blocky/util.Architecture=${ARCH}

SUB_FILES=	pkg-message

PLIST_FILES=	"@sample etc/blocky-config.yml.sample" \
		sbin/blocky

post-install:
	${INSTALL_DATA} ${FILESDIR}/blocky-config.yml.sample ${STAGEDIR}${PREFIX}/etc/blocky-config.yml.sample

.include <bsd.port.mk>
