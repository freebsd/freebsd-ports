PORTNAME=	bson
PORTVERSION=	5.2.1
CATEGORIES=	devel rubygems
MASTER_SITES=	RG

MAINTAINER=	ruby@FreeBSD.org
COMMENT=	Full featured BSON specification implementation in Ruby
WWW=		https://github.com/mongodb/bson-ruby

LICENSE=	APACHE20
LICENSE_FILE=	${WRKSRC}/LICENSE

RUN_DEPENDS=	rubygem-base64>=0:converters/rubygem-base64 \
		rubygem-bigdecimal>=0:math/rubygem-bigdecimal \
		rubygem-ostruct>=0:devel/rubygem-ostruct

USES=		cpe gem

CPE_VENDOR=	mongodb

.include <bsd.port.mk>
