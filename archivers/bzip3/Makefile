PORTNAME=	bzip3
DISTVERSION=	1.5.5
PORTREVISION=	1
CATEGORIES=	archivers
MASTER_SITES=	https://github.com/kspalaiologos/${PORTNAME}/releases/download/${DISTVERSION}/

MAINTAINER=	ehaupt@FreeBSD.org
COMMENT=	Better and stronger spiritual successor to BZip2
WWW=		https://github.com/kspalaiologos/bzip3

LICENSE=	Apache-2.0 BSD2CLAUSE LGPL-3.0-or-later
LICENSE_COMB=	multi
LICENSE_FILE_Apache-2.0=	${WRKSRC}/3rdparty/libsais-LICENSE
LICENSE_FILE_LGPL-3.0-or-later=	${WRKSRC}/LICENSE

USES=		cpe libtool pkgconfig tar:xz
CPE_VENDOR=	bzip3_project
USE_LDCONFIG=	yes
GNU_CONFIGURE=	yes

INSTALL_TARGET=	install-strip

.include <bsd.port.mk>
