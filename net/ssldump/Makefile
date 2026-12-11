PORTNAME=	ssldump
DISTVERSIONPREFIX=	v
DISTVERSION=	1.9
CATEGORIES=	net security

MAINTAINER=	longros@FreeBSD.org
COMMENT=	SSLv3/TLS network protocol analyzer
WWW=		https://github.com/adulau/ssldump

LICENSE=	BSD4CLAUSE
LICENSE_FILE=	${WRKSRC}/COPYRIGHT

LIB_DEPENDS=	libjson-c.so:devel/json-c \
		libnet.so:net/libnet

USES=		cmake cpe ssl
CPE_VENDOR=	rtfm
USE_GITHUB=	yes
GH_ACCOUNT=	adulau

PLIST_FILES=	bin/ssldump \
		share/man/man1/ssldump.1.gz

.include <bsd.port.mk>
