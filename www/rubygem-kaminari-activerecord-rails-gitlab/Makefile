PORTNAME=	kaminari-activerecord
PORTVERSION=	1.2.2
PORTREVISION=	1
CATEGORIES=	www rubygems
MASTER_SITES=	RG
PKGNAMESUFFIX=	-rails-gitlab

MAINTAINER=	ruby@FreeBSD.org
COMMENT=	Kaminari Active Record adapter
WWW=		https://github.com/kaminari/kaminari/tree/master/kaminari-activerecord

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/MIT-LICENSE

RUN_DEPENDS=	rubygem-activerecord-gitlab>=0:databases/rubygem-activerecord-gitlab \
		rubygem-kaminari-core-gitlab>=${PORTVERSION}:www/rubygem-kaminari-core-gitlab

USES=		cpe gem
CPE_VENDOR=	kaminari_project
CPE_PRODUCT=	kaminari

NO_ARCH=	yes

.include <bsd.port.mk>
