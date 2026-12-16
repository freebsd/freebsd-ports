PORTNAME=	dejapdf
DISTVERSIONPREFIX=	v
DISTVERSION=	1.1.79
PORTREVISION=	1
CATEGORIES=	converters

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

MAINTAINER=	osa@FreeBSD.org
COMMENT=	DjVu to PDF converter
WWW=		https://github.com/sergev/dejapdf

NOT_FOR_ARCHS=	i386
NOT_FOR_ARCHS_REASON=	i386 is not supported

USES=		go:no_targets

USE_GITHUB=	yes
GH_ACCOUNT=	sergev

PLIST_FILES=	bin/${PORTNAME}

do-install:
	${INSTALL_PROGRAM} ${WRKSRC}/${PORTNAME} \
		${STAGEDIR}${PREFIX}/bin

.include <bsd.port.mk>
