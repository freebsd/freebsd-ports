PORTNAME=	kividb
DISTVERSIONPREFIX=	v
DISTVERSION=	1.3.1
PORTREVISION=	1
CATEGORIES=	databases

MAINTAINER=	osa@FreeBSD.org
COMMENT=	Fast, multi-threaded Redis and Valkey
WWW=		https://kividb.io/

LICENSE=	AGPLv3
LICENSE_FILE=	${WRKSRC}/LICENSE

LIB_DEPENDS=	libzstd.so:archivers/zstd

USES=		cargo cpe
CPE_VENDOR=	kividb
CPE_PRODUCT=	kividb

USE_GITHUB=	yes
GH_ACCOUNT=	kividbio
GH_PROJECT=	kividb

PLIST_FILES=	bin/kividb

.include <bsd.port.mk>
