PORTNAME=	flipper
PORTVERSION=	1.5.1
CATEGORIES=	devel rubygems
MASTER_SITES=	RG

MAINTAINER=	sunpoet@FreeBSD.org
COMMENT=	Beautiful, performant feature flags for Ruby and Rails
WWW=		https://www.flippercloud.io/ \
		https://github.com/flippercloud/flipper

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

RUN_DEPENDS=	rubygem-logger>=0<2:devel/rubygem-logger \
		rubygem-pstore>=0<1:devel/rubygem-pstore

USES=		gem

NO_ARCH=	yes

PLIST_FILES=	bin/flipper

.include <bsd.port.mk>
