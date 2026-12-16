PORTNAME=	nkeys
DISTVERSIONPREFIX=	v
DISTVERSION=	0.4.18
PORTREVISION=	1
CATEGORIES=	net
PKGNAMEPREFIX=	nats-

MAINTAINER=	olgeni@FreeBSD.org
COMMENT=	Public-key signature system based on Ed25519 for the NATS ecosystem
WWW=		https://github.com/nats-io/nkeys

LICENSE=	APACHE20
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		cpe go:modules

CPE_VENDOR=	nats

GO_MODULE=	github.com/nats-io/nkeys
GO_TARGET=	./nk
GO_LDFLAGS=	-X main.Version=${DISTVERSIONFULL}

PLIST_FILES=	bin/nk \
		share/doc/${PORTNAME}/README.md

post-install:
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
	${INSTALL_DATA} ${WRKSRC}/README.md ${STAGEDIR}${DOCSDIR}

.include <bsd.port.mk>
