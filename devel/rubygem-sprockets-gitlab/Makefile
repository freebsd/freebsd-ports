PORTNAME=	sprockets
PORTVERSION=	4.4.1
CATEGORIES=	devel rubygems
MASTER_SITES=	RG
PKGNAMESUFFIX=	-gitlab

MAINTAINER=	mfechner@FreeBSD.org
COMMENT=	Ruby library that preprocesses and concatenates JavaScript files
WWW=		https://github.com/rails/sprockets

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/MIT-LICENSE

RUN_DEPENDS=	rubygem-concurrent-ruby>=1.1<2:devel/rubygem-concurrent-ruby \
		rubygem-logger-gitlab>=0:devel/rubygem-logger-gitlab \
		rubygem-rack-gitlab>=2.2.4<4:www/rubygem-rack-gitlab

USES=		cpe gem

CPE_VENDOR=	sprockets_project

NO_ARCH=	yes

post-install:
	@${RM} ${STAGEDIR}${PREFIX}/bin/sprockets

.include <bsd.port.mk>
