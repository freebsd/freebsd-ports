PORTNAME=	irccat
DISTVERSIONPREFIX=	v
DISTVERSION=	0.4.13
PORTREVISION=	10
CATEGORIES=	irc
PATCH_SITES=	https://github.com/skunkwerks/irccat/commit/
PATCHFILES=	1ec7751398d55af8102120c9553cb0bd91390a40.patch:-p1 # https://github.com/irccloud/irccat/pull/41

MAINTAINER=	dch@FreeBSD.org
COMMENT=	Send events to IRC channels from scripts and other applications
WWW=		https://github.com/irccloud/irccat

LICENSE=	GPLv3
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		go:modules
USE_RC_SUBR=	irccat

GO_MODULE=	github.com/irccloud/irccat

SUB_FILES=	pkg-message

PLIST_FILES=	"@sample ${ETCDIR}/irccat.yaml.sample" \
		bin/${PORTNAME}

post-install:
	@${MKDIR} ${STAGEDIR}${ETCDIR}
	${INSTALL_DATA} ${WRKSRC}/examples/irccat.json \
		${STAGEDIR}${ETCDIR}/irccat.yaml.sample

.include <bsd.port.mk>
