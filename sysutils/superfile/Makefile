PORTNAME=	superfile
DISTVERSIONPREFIX=	v
DISTVERSION=	1.6.1
PORTREVISION=	1
PORTEPOCH=	2
CATEGORIES=	sysutils

MAINTAINER=	fuz@FreeBSD.org
COMMENT=	Terminal file manager
WWW=		https://github.com/yorukot/superfile

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		go:modules

GO_MODULE=	github.com/yorukot/superfile

PLIST_FILES=	bin/superfile bin/spf

post-install:
	${LN}	${STAGEDIR}${PREFIX}/bin/superfile ${STAGEDIR}${PREFIX}/bin/spf

.include <bsd.port.mk>
