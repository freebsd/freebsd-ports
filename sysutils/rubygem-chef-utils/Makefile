PORTNAME=	chef-utils
PORTVERSION=	19.4.46
CATEGORIES=	sysutils rubygems
MASTER_SITES=	RG

MAINTAINER=	sunpoet@FreeBSD.org
COMMENT=	Basic utility functions for Core Chef Infra development
WWW=		https://github.com/chef/chef/tree/main/chef-utils

LICENSE=	APACHE20
LICENSE_FILE=	${WRKSRC}/LICENSE

RUN_DEPENDS=	rubygem-concurrent-ruby>=1.3.7:devel/rubygem-concurrent-ruby

USES=		cpe gem
CPE_PRODUCT=	chef

NO_ARCH=	yes

.include <bsd.port.mk>
