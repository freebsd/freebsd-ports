PORTNAME=	omniauth-saml
DISTVERSION=	1.10.6
PORTREVISION=	1
CATEGORIES=	security rubygems
MASTER_SITES=	RG
PKGNAMESUFFIX=	1

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	OmniAuth strategy for SAML
WWW=		https://github.com/omniauth/omniauth-saml

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE.md

DEPRECATED=	Unused OmniAuth 1.x branch, OmniAuth 1.9 gets no security fixes, use security/rubygem-omniauth-saml instead
EXPIRATION_DATE=	2027-01-25

RUN_DEPENDS=	rubygem-omniauth1>=1.3.2:security/rubygem-omniauth1 \
		rubygem-ruby-saml>=1.9<2:security/rubygem-ruby-saml

USES=		cpe gem

CPE_VENDOR=	omniauth
CPE_PRODUCT=	${PORTNAME:tl:S/-/_/g}

NO_ARCH=	yes

.include <bsd.port.mk>
