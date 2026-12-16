PORTNAME=	chef-config
PORTVERSION=	18.9.4
CATEGORIES=	sysutils rubygems
MASTER_SITES=	RG
PKGNAMESUFFIX=	18

MAINTAINER=	sunpoet@FreeBSD.org
COMMENT=	Default configuration and config loading library for Chef
WWW=		https://github.com/chef/chef/tree/main/chef-config

LICENSE=	APACHE20
LICENSE_FILE=	${WRKSRC}/LICENSE

RUN_DEPENDS=	rubygem-addressable>=0:www/rubygem-addressable \
		rubygem-chef-utils18>=${PORTVERSION}<${PORTVERSION}_99:sysutils/rubygem-chef-utils18 \
		rubygem-fuzzyurl>=0:www/rubygem-fuzzyurl \
		rubygem-mixlib-config>=2.2.12<4.0:devel/rubygem-mixlib-config \
		rubygem-mixlib-shellout>=2.0<4.0:devel/rubygem-mixlib-shellout \
		rubygem-tomlrb1>=1.2<2:textproc/rubygem-tomlrb1

USES=		cpe gem
CPE_PRODUCT=	chef

NO_ARCH=	yes

PORTSCOUT=	limit:^18\.

.include <bsd.port.mk>
