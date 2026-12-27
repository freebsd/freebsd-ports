PORTNAME=	tele
DISTVERSIONPREFIX=	v
DISTVERSION=	2.1.10
CATEGORIES=	net-im

MAINTAINER=	garga@FreeBSD.org
COMMENT=	Keyboard-first terminal Telegram client with daemon and CLI
WWW=		https://github.com/sorokin-vladimir/tele

LICENSE=	GPLv3
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		go:1.26+,modules
USE_GITHUB=	yes
GH_ACCOUNT=	sorokin-vladimir

GO_MOD_DIST=	github
GO_MODULE=	github.com/${GH_ACCOUNT}/${PORTNAME}
GO_TARGET=	./cmd/${PORTNAME}
GO_LDFLAGS=	-w -X ${GO_MODULE}/internal/version.Version=${DISTVERSION}

CGO_ENABLED=	0

PLIST_FILES=	bin/${PORTNAME}
PORTEXAMPLES=	config.yml.example

OPTIONS_DEFINE=	EXAMPLES

post-install-EXAMPLES-on:
	@${MKDIR} ${STAGEDIR}${EXAMPLESDIR}
	${INSTALL_DATA} ${WRKSRC}/config.yml.example ${STAGEDIR}${EXAMPLESDIR}

.include <bsd.port.mk>
