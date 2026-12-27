PORTNAME=	librdata
PORTVERSION=	0.1.0.g20261016
CATEGORIES=	math

MAINTAINER=	sunpoet@FreeBSD.org
COMMENT=	Read and write R data frames from C
WWW=		https://github.com/WizardMac/librdata

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		autoreconf compiler:c11 gettext-tools libtool

USE_GITHUB=	yes
GH_ACCOUNT=	WizardMac
GH_TAGNAME=	321fd18

GNU_CONFIGURE=	yes
INSTALL_TARGET=	install-strip
TEST_TARGET=	check
USE_LDCONFIG=	yes

post-install:
	${INSTALL_DATA} ${WRKSRC}/src/rdata_io_unistd.h ${STAGEDIR}${PREFIX}/include/rdata_io_unistd.h

.include <bsd.port.mk>
