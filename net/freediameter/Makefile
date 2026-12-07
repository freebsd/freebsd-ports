PORTNAME=	freediameter
PORTVERSION=	2.0.0
CATEGORIES=	net

MAINTAINER=	ports@FreeBSD.org
COMMENT=	Open source Diameter protocol implementation
WWW=		https://github.com/freeDiameter/freeDiameter/

LICENSE=	BSD3CLAUSE
LICENSE_FILE=	${WRKSRC}/LICENSE

LIB_DEPENDS=	libgcrypt.so:security/libgcrypt \
		libgnutls.so:security/gnutls \
		libidn2.so:dns/libidn2

USES=		bison cmake:testing cpe pkgconfig tar:bzip2

USE_LDCONFIG=	yes
USE_RC_SUBR=	freediameterd

USE_GITHUB=	yes
GH_ACCOUNT=	freeDiameter
GH_PROJECT=	freeDiameter

CMAKE_ON=	SCTP_USE_MAPPED_ADDRESSES \
		DISABLE_SCTP

post-patch:
	@${REINPLACE_CMD} \
		-e 's|/etc/ssl/certs/freeDiameter.pem|${PREFIX}/etc/freeDiameter/freeDiameter.pem|' \
		-e 's|/etc/ssl/private/freeDiameter.key|${PREFIX}/etc/freeDiameter/freeDiameter.key|' \
		-e 's|/etc/freeDiameter.d/|${PREFIX}/etc/freeDiameter/freeDiameter.d/|' \
		${WRKSRC}/doc/freediameter.conf.sample

post-install:
	@${MKDIR} ${STAGEDIR}${PREFIX}/etc/freeDiameter
	${INSTALL_DATA} ${WRKSRC}/doc/freediameter.conf.sample \
		${STAGEDIR}${PREFIX}/etc/freeDiameter/freeDiameter.conf.sample

.include <bsd.port.mk>
