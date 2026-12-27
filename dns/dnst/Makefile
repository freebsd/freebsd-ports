PORTNAME=	dnst
DISTVERSIONPREFIX=	v
DISTVERSION=	0.3.1-alpha
PORTREVISION=	1
CATEGORIES=	dns net

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	DNS administration toolbox including re-implementations of important ldns programs
WWW=		https://github.com/NLnetLabs/dnst
#
LICENSE=	BSD-3-Clause
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		cargo ssl
CARGO_ENV+=	OPENSSL_NO_VENDOR=1
#CPE_VENDOR=	nlnetlabs
USE_GITHUB=	yes
GH_ACCOUNT=	NLnetLabs

PLIST_FILES=	bin/dnst bin/ldns

.include <bsd.port.mk>
