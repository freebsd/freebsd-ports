PORTNAME=	mp4v2
PORTVERSION=	2.1.4
CATEGORIES=	multimedia
MASTER_SITES=	https://github.com/enzo1982/mp4v2/releases/download/v${PORTVERSION}/

MAINTAINER=	multimedia@FreeBSD.org
COMMENT=	Library and tools to read, create, and modify mp4 files
WWW=		https://mp4v2.org/ \
		https://github.com/enzo1982/mp4v2

LICENSE=	MPL-1.1
LICENSE_FILE=	${WRKSRC}/COPYING

USES=		cmake cpe tar:bzip2
CPE_VENDOR=	enzo1982
USE_LDCONFIG=	yes

post-install:
	${INSTALL_MAN} ${WRKSRC}/doc/man/man1/*.1 ${STAGEDIR}${PREFIX}/share/man/man1

.include <bsd.port.mk>
