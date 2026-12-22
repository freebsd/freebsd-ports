PORTNAME=	plv8
PORTVERSION=	3.2.4
DISTVERSIONPREFIX=	v
PORTREVISION=	1
CATEGORIES=	databases
PKGNAMEPREFIX=	postgresql${PGSQL_VER:S/.//}-
PKGNAMESUFFIX=	js

MAINTAINER=	mizhka@FreeBSD.org
COMMENT=	PL/v8js procedural language for PostgreSQL database
WWW=		https://plv8.github.io/

LICENSE=	PostgreSQL

BUILD_DEPENDS=	bash:shells/bash
LIB_DEPENDS=	libv8.so:lang/v8

USES=		compiler:c++20-lang gmake pgsql
USE_GITHUB=	yes
PLIST_SUB=	PORTVERSION="${PORTVERSION}"

# The configuration of libv8 (pointer compression, sandbox and others) comes
# from v8-gn.h, which v8config.h includes
CXXFLAGS+=	-std=c++20 -fno-rtti -DV8_CPPGC_MICROTASK_QUEUE=1
MAKE_ARGS=	CUSTOM_CC=${CXX} CCFLAGS="${CXXFLAGS}"

.include <bsd.port.mk>
