PORTNAME=	openbmp
DISTVERSIONPREFIX=	v
DISTVERSION=	0.14.0
PORTREVISION=	13
CATEGORIES=	net-mgmt

MAINTAINER=	pizzamig@FreeBSD.org
COMMENT=	OpenBMP Server Collector
WWW=		https://github.com/SNAS/openbmp

LICENSE=	EPL
LICENSE_FILE=	${WRKSRC}/LICENSE

DEPRECATED=	Fails to build with CMake 4 and is unmaintained upstream, use pmbmpd from net-mgmt/pmacct instead
EXPIRATION_DATE=	2027-02-01

BUILD_DEPENDS=	${LOCALBASE}/include/boost/exception/all.hpp:devel/boost-libs
LIB_DEPENDS=	librdkafka.so:net/librdkafka \
		libsasl2.so:security/cyrus-sasl2 \
		libyaml-cpp.so:devel/yaml-cpp

USES=		cmake compiler:c++11-lang ssl
USE_GITHUB=	yes
GH_ACCOUNT=	OpenBMP

.include <bsd.port.mk>
