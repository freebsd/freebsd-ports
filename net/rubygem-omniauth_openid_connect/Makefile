PORTNAME=	omniauth_openid_connect
PORTVERSION=	0.8.2
CATEGORIES=	net rubygems
MASTER_SITES=	RG

MAINTAINER=	mfechner@FreeBSD.org
COMMENT=	OpenID Connect Strategy for OmniAuth
WWW=		https://github.com/m0n9oose/omniauth_openid_connect

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE.txt

RUN_DEPENDS=	rubygem-omniauth-gl>=1.9<3:security/rubygem-omniauth-gl \
		rubygem-openid_connect>=2.2<3:net/rubygem-openid_connect \
		rubygem-ostruct>=0.6.3<0.7:devel/rubygem-ostruct

USES=		gem

NO_ARCH=	yes

.include <bsd.port.mk>
