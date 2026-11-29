PORTNAME=	cbor
PORTVERSION=	0.6.2.2
CATEGORIES=	devel rubygems
MASTER_SITES=	RG

MAINTAINER=	mfechner@FreeBSD.org
COMMENT=	Library for CBOR binary object representation
WWW=		https://cbor.io/

LICENSE=	Apache-2.0

USES=		gem

PIE_UNSAFE=	yes

.include <bsd.port.options.mk>

.if ${OPSYS} == FreeBSD
CONFIGURE_ARGS+=	--with-cflags="-Wno-error=incompatible-function-pointer-types"
.endif

.include <bsd.port.mk>
