PORTNAME=	tgpt
DISTVERSIONPREFIX=	v
DISTVERSION=	2.17.0
PORTREVISION=	1
CATEGORIES=	www

MAINTAINER=	nxjoseph@FreeBSD.org
COMMENT=	AI Chatbots in terminal without needing API keys
WWW=		https://github.com/aandrew-me/tgpt

LICENSE=	GPLv3
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		go:1.27+,modules
GO_MODULE=	github.com/aandrew-me/tgpt/v2

post-patch:
	${CP} ${FILESDIR}/modules.txt ${WRKSRC}/vendor

PLIST_FILES=	bin/tgpt

.include <bsd.port.mk>
