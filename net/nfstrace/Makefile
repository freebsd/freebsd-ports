PORTNAME=	nfstrace
DISTVERSION=	0.4.3.2
PORTREVISION=	6
CATEGORIES=	net

MAINTAINER=	ehaupt@FreeBSD.org
COMMENT=	NFS and CIFS tracing/monitoring/capturing/analyzing tool
WWW=		https://github.com/epam/nfstrace

LICENSE=	GPL-2.0-only
LICENSE_FILE=	${WRKSRC}/LICENSE

LIB_DEPENDS=	libjson-c.so:devel/json-c

USES=		cmake localbase:ldflags
USE_GITHUB=	yes
GH_ACCOUNT=	epam

CMAKE_ARGS+=	-DJSON_INCLUDE_DIR="${LOCALBASE}/include/json-c"
CFLAGS+=	-Wno-deprecated-copy -Wno-format -Wno-unused-function

.include <bsd.port.options.mk>

.if ${OSVERSION} >= 1600000
EXTRA_PATCHES=	${PATCHDIR}/extra-patch-src_protocols_nfs_nfs__procedure.h
.endif

.include <bsd.port.mk>
