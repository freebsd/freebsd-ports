PORTNAME=	ssldump
DISTVERSIONPREFIX=	v
DISTVERSION=	2.0
CATEGORIES=	net security

MAINTAINER=	longros@FreeBSD.org
COMMENT=	SSLv3/TLS network protocol analyzer
WWW=		https://github.com/adulau/ssldump

LICENSE=	BSD4CLAUSE
LICENSE_FILE=	${WRKSRC}/COPYRIGHT

LIB_DEPENDS=	libjson-c.so:devel/json-c \
		libnet.so:net/libnet

USES=		cmake:testing cpe python:test ssl
CPE_VENDOR=	rtfm
USE_GITHUB=	yes
GH_ACCOUNT=	adulau

CMAKE_OFF=	BUILD_TESTING

PLIST_FILES=	bin/ssldump \
		share/man/man1/ssldump.1.gz

.include <bsd.port.mk>
