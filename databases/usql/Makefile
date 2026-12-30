PORTNAME=	usql
DISTVERSIONPREFIX=	v
DISTVERSION=	0.22.2
CATEGORIES=	databases

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Universal command-line interface for SQL databases
WWW=		https://github.com/xo/usql

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

LIB_DEPENDS=	libduckdb.so:databases/duckdb \
		libresvg.so:graphics/resvg-capi

USES=		go:modules

GO_MODULE=	github.com/xo/usql
CGO_ENABLED=	1
CGO_CFLAGS+=	-I${LOCALBASE}/include
CGO_LDFLAGS+=	-L${LOCALBASE}/lib -lduckdb \
		-lm
GO_BUILDFLAGS+=	-tags="duckdb_use_lib"

MAKE_ENV+=	CGO_ENABLED=${CGO_ENABLED} \
		CGO_CFLAGS="${CGO_CFLAGS}" \
		CGO_LDFLAGS="${CGO_LDFLAGS}"

PLIST_FILES=	bin/usql

.include <bsd.port.mk>
