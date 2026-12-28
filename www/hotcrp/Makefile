PORTNAME=	hotcrp
PORTVERSION=	3.5
CATEGORIES=	www
MASTER_SITES=	${WWW}

MAINTAINER=	ports@FreeBSD.org
COMMENT=	Web-based conference management software
WWW=		https://www.read.seas.harvard.edu/~kohler/hotcrp/

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

RUN_DEPENDS=	pdftohtml:graphics/poppler-utils

USES=		cpe mysql:server perl5 php
USE_PERL5=	run
USE_PHP=	ctype curl fileinfo gd intl mysqli openssl posix session zip \
		zlib

NO_BUILD=	yes
SUB_FILES=	pkg-message

do-install:
	cd ${WRKSRC} && ${COPYTREE_SHARE} . ${STAGEDIR}${WWWDIR}

.include <bsd.port.mk>
