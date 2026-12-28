PORTNAME=	omniauth-oauth2
PORTVERSION=	1.10.2
CATEGORIES=	net rubygems
MASTER_SITES=	RG

MAINTAINER=	ruby@FreeBSD.org
COMMENT=	Abstract OAuth2 strategy for OmniAuth
WWW=		https://github.com/omniauth/omniauth-oauth2

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE.md

RUN_DEPENDS=	rubygem-oauth2>=2.0.26<3:net/rubygem-oauth2 \
		rubygem-omniauth>=2.3.1<3:security/rubygem-omniauth

USES=		cpe gem
CPE_VENDOR=	omniauth-oauth2_project
CPE_TARGET_SW=	ruby

NO_ARCH=	yes

.include <bsd.port.mk>
