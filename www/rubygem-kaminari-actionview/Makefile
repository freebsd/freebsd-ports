PORTNAME=	kaminari-actionview
PORTVERSION=	1.3.3
CATEGORIES=	www rubygems
MASTER_SITES=	RG

MAINTAINER=	sunpoet@FreeBSD.org
COMMENT=	Kaminari Action View adapter
WWW=		https://github.com/kaminari/kaminari/tree/master/kaminari-actionview

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/MIT-LICENSE

RUN_DEPENDS=	rubygem-actionview4>=0:devel/rubygem-actionview4 \
		rubygem-kaminari-core>=${PORTVERSION}:www/rubygem-kaminari-core

USES=		cpe gem
CPE_VENDOR=	kaminari_project
CPE_PRODUCT=	kaminari

NO_ARCH=	yes

.include <bsd.port.mk>
