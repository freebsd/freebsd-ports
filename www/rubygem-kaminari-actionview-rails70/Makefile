PORTNAME=	kaminari-actionview
PORTVERSION=	1.3.3
CATEGORIES=	www rubygems
MASTER_SITES=	RG
PKGNAMESUFFIX=	-rails70

MAINTAINER=	ruby@FreeBSD.org
COMMENT=	Kaminari Action View adapter
WWW=		https://github.com/kaminari/kaminari/tree/master/kaminari-actionview

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/MIT-LICENSE

RUN_DEPENDS=	rubygem-actionview70>=0:devel/rubygem-actionview70 \
		rubygem-kaminari-core>=${PORTVERSION}<${PORTVERSION}_99:www/rubygem-kaminari-core

USES=		cpe gem
CPE_VENDOR=	kaminari_project
CPE_PRODUCT=	kaminari

NO_ARCH=	yes

.include <bsd.port.mk>
