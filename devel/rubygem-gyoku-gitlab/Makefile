PORTNAME=	gyoku
DISTVERSION=	1.4.0
CATEGORIES=	devel rubygems
MASTER_SITES=	RG
PKGNAMESUFFIX=	-gitlab

MAINTAINER=	mfechner@FreeBSD.org
COMMENT=	Library for translating Ruby hashes to XML
WWW=		https://github.com/savonrb/gyoku

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/MIT-LICENSE

RUN_DEPENDS=	rubygem-builder>=2.1.2:devel/rubygem-builder \
		rubygem-rexml-gitlab>=3.0<4:textproc/rubygem-rexml-gitlab

USES=		gem

NO_ARCH=	yes

.include <bsd.port.mk>
