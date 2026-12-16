PORTNAME=	activestorage
PORTVERSION=	5.2.8.1
PORTREVISION=	2
CATEGORIES=	net rubygems
MASTER_SITES=	RG
PKGNAMESUFFIX=	52

MAINTAINER=	sunpoet@FreeBSD.org
COMMENT=	Attach cloud and local files in Rails applications
WWW=		https://rubyonrails.org/ \
		https://github.com/rails/rails/tree/main/activestorage

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/MIT-LICENSE

RUN_DEPENDS=	rubygem-actionpack52>=${PORTVERSION}:www/rubygem-actionpack52 \
		rubygem-activerecord52>=${PORTVERSION}:databases/rubygem-activerecord52 \
		rubygem-marcel>=2.0<3:devel/rubygem-marcel

USES=		cpe gem
CPE_VENDOR=	rubyonrails
CPE_PRODUCT=	rails

NO_ARCH=	yes

PORTSCOUT=	limit:^5\.2\.

.include <bsd.port.mk>
