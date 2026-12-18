PORTNAME=	icingaweb2-module-vspheredb
DISTVERSIONPREFIX=	v
DISTVERSION=	1.8.5
CATEGORIES=	net-mgmt www
PKGNAMESUFFIX=	${PHP_PKGNAMESUFFIX}

MAINTAINER=	gettoknowmi@yahoo.com
COMMENT=	Easily Monitor Vsphere with Icinga
WWW=		https://github.com/Icinga/icingaweb2-module-vspheredb

LICENSE=	GPLv2
LICENSE_FILE=	${WRKSRC}/LICENSE

RUN_DEPENDS=	icingaweb2${PHP_PKGNAMESUFFIX}>=2.11.4:net-mgmt/icingaweb2@${PHP_FLAVOR} \
		icingaweb2-module-incubator${PHP_PKGNAMESUFFIX}>=0.23.0:net-mgmt/icingaweb2-module-incubator@${PHP_FLAVOR} \
		icinga-php-library${PHP_PKGNAMESUFFIX}>=0.15.0:net-mgmt/icinga-php-library@${PHP_FLAVOR} \
		icinga-php-thirdparty${PHP_PKGNAMESUFFIX}>=0.15.3:net-mgmt/icinga-php-thirdparty@${PHP_FLAVOR}

USES=		mysql php:web,flavors

USE_GITHUB=	yes
GH_ACCOUNT=	icinga

IGNORE_WITH_PHP=	86

WWWDIR?=	${PREFIX}/www/icingaweb2/modules/${PORTNAME:C/^.*-//}

NO_ARCH=	yes
NO_BUILD=	yes

SUB_FILES=	vspheredb

do-install:
	${INSTALL_SCRIPT} ${WRKDIR}/vspheredb ${STAGEDIR}${PREFIX}/etc/rc.d
	@${MKDIR} ${STAGEDIR}${WWWDIR}
	(cd ${WRKSRC} && \
		${COPYTREE_SHARE} . ${STAGEDIR}${WWWDIR})

.include <bsd.port.mk>
