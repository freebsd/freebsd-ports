PORTNAME=	ruby-saml
PORTVERSION=	1.18.1
PORTREVISION=	1
CATEGORIES=	security rubygems
MASTER_SITES=	RG
PKGNAMESUFFIX=	-gitlab

MAINTAINER=	mfechner@FreeBSD.org
COMMENT=	SAML toolkit for Ruby on Rails
WWW=		https://developers.onelogin.com/saml/ruby \
		https://github.com/SAML-Toolkits/ruby-saml

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

RUN_DEPENDS=	rubygem-nokogiri>=1.13.10:textproc/rubygem-nokogiri \
		rubygem-rexml-gitlab>=0:textproc/rubygem-rexml-gitlab

USES=		cpe gem

CPE_VENDOR=	onelogin

NO_ARCH=	yes

.include <bsd.port.mk>
