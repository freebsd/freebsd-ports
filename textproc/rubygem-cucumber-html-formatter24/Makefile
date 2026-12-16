PORTNAME=	cucumber-html-formatter
PORTVERSION=	24.4.0
CATEGORIES=	textproc rubygems
MASTER_SITES=	RG
PKGNAMESUFFIX=	24

MAINTAINER=	sunpoet@FreeBSD.org
COMMENT=	HTML formatter for Cucumber
WWW=		https://github.com/cucumber/html-formatter

LICENSE=	MIT

RUN_DEPENDS=	rubygem-cucumber-messages>=23<36:devel/rubygem-cucumber-messages

USES=		gem

NO_ARCH=	yes

PORTSCOUT=	limit:^24\.

post-install:
	${RM} ${STAGEDIR}${PREFIX}/bin/cucumber-html-formatter

.include <bsd.port.mk>
