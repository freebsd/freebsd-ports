PORTNAME=	lbuchs-webauthn
DISTVERSIONPREFIX=	v
DISTVERSION=	2.2.0
CATEGORIES=	security
PKGNAMEPREFIX=	${PHP_PKGNAMEPREFIX}

MAINTAINER=	dvl@FreeBSD.org
COMMENT=	Small WebAuthn (FIDO2 and passkey) server library
WWW=		https://github.com/lbuchs/WebAuthn

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		php:flavors
USE_GITHUB=	yes
GH_ACCOUNT=	lbuchs
GH_PROJECT=	WebAuthn
USE_PHP=	mbstring openssl

NO_ARCH=	yes
NO_BUILD=	yes

do-install:
	@${MKDIR} ${STAGEDIR}${PREFIX}/share/pear/lbuchs/WebAuthn
	(cd ${WRKSRC}/src && ${COPYTREE_SHARE} . ${STAGEDIR}${PREFIX}/share/pear/lbuchs/WebAuthn)

.include <bsd.port.mk>
