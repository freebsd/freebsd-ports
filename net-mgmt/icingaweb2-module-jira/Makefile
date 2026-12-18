PORTNAME=	icingaweb2-module-jira
DISTVERSIONPREFIX=	v
DISTVERSION=	1.5.0
CATEGORIES=	net-mgmt www
PKGNAMESUFFIX=	${PHP_PKGNAMESUFFIX}

MAINTAINER=	gettoknowmi@yahoo.com
COMMENT=	Jira integration into Icinga Web 2
WWW=		https://github.com/Icinga/icingaweb2-module-jira

LICENSE=	GPLv3+
LICENSE_FILE=	${WRKSRC}/LICENSE.md

RUN_DEPENDS=	icingaweb2${PHP_PKGNAMESUFFIX}>=2.12.5:net-mgmt/icingaweb2@${PHP_FLAVOR} \
		icinga-php-library${PHP_PKGNAMESUFFIX}>=0.19.0:net-mgmt/icinga-php-library@${PHP_FLAVOR}

USES=		cpe php:web,flavors

CPE_VENDOR=	icinga
CPE_PRODUCT=	icinga_web_jira_integration

USE_GITHUB=	yes
GH_ACCOUNT=	icinga

IGNORE_WITH_PHP=	86

WWWDIR?=	${PREFIX}/www/icingaweb2/modules/${PORTNAME:C/^.*-//}

NO_ARCH=	yes
NO_BUILD=	yes

do-install:
	@${MKDIR} ${STAGEDIR}${WWWDIR}
	(cd ${WRKSRC} && \
		${COPYTREE_SHARE} . ${STAGEDIR}${WWWDIR})

.include <bsd.port.mk>
