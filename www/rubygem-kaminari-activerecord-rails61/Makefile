PORTNAME=	kaminari-activerecord
PORTVERSION=	1.3.3
CATEGORIES=	www rubygems
MASTER_SITES=	RG
PKGNAMESUFFIX=	-rails61

MAINTAINER=	ruby@FreeBSD.org
COMMENT=	Kaminari Active Record adapter
WWW=		https://github.com/kaminari/kaminari/tree/master/kaminari-activerecord

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/MIT-LICENSE

RUN_DEPENDS=	rubygem-activerecord61>=0:databases/rubygem-activerecord61 \
		rubygem-kaminari-core>=${PORTVERSION}<${PORTVERSION}_99:www/rubygem-kaminari-core

USES=		cpe gem
CPE_VENDOR=	kaminari_project
CPE_PRODUCT=	kaminari

NO_ARCH=	yes

.include <bsd.port.mk>
