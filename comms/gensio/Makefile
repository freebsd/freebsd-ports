PORTNAME=	gensio
PORTVERSION=	2.8.12
CATEGORIES=	comms
MASTER_SITES=	https://github.com/cminyard/gensio/releases/download/v${PORTVERSION}/

MAINTAINER=	rodrigo@FreeBSD.org
COMMENT=	General Stream I/O framework
WWW=		https://github.com/cminyard/gensio

LICENSE=	GPL-2.0-only LGPL-2.1-only
LICENSE_COMB=	dual
LICENSE_FILE_GPLv2=	${WRKSRC}/COPYING
LICENSE_FILE_LGPL21=	${WRKSRC}/COPYING.LIB

USES=		gmake libtool ssl
GNU_CONFIGURE=	yes

.include <bsd.port.mk>
