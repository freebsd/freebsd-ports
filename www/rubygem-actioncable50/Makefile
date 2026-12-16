PORTNAME=	actioncable
PORTVERSION=	5.0.7.2
CATEGORIES=	www rubygems
MASTER_SITES=	RG
PKGNAMESUFFIX=	50

MAINTAINER=	sunpoet@FreeBSD.org
COMMENT=	Integrated WebSockets for Rails
WWW=		https://rubyonrails.org/ \
		https://github.com/rails/rails/tree/main/actioncable

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/MIT-LICENSE

RUN_DEPENDS=	rubygem-actionpack50>=${PORTVERSION}:www/rubygem-actionpack50 \
		rubygem-nio4r>=1.2<3.0:devel/rubygem-nio4r \
		rubygem-websocket-driver>=0.6.1<1:www/rubygem-websocket-driver

USES=		cpe gem
CPE_VENDOR=	rubyonrails
CPE_PRODUCT=	rails

NO_ARCH=	yes

PORTSCOUT=	limit:^5\.0\.

.include <bsd.port.mk>
