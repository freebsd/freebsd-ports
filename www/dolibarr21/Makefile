PORTNAME=	dolibarr21
DISTVERSION=	21.0.4
PORTREVISION=	2
CATEGORIES=	www finance

MAINTAINER=	acm@FreeBSD.org
COMMENT=	Modern software package to manage your company or foundation
WWW=		https://www.dolibarr.org/

LICENSE=	GPL-3.0-only

DEPRECATED=	Unsupported upstream and affected by unfixed vulnerabilities, migrate to www/dolibarr or www/dolibarr23
EXPIRATION_DATE=2027-01-31

USE_GITHUB=	yes
GH_ACCOUNT=	${PORTNAME:S/d/D/:S/21//}
GH_PROJECT=	dolibarr

USES=		cpe php:web
USE_PHP=	calendar curl gd intl session
NO_BUILD=	yes
NO_ARCH=	yes
SUB_FILES=	pkg-message
PLIST_SUB=	WWWOWN=${WWWOWN} WWWGRP=${WWWGRP}

CPE_VENDOR=	dolibarr
CPE_PRODUCT=	dolibarr_erp/crm

OPTIONS_DEFINE=		MYSQL PGSQL
OPTIONS_DEFAULT=	PGSQL

MYSQL_USE=		PHP=mysqli
PGSQL_USE=		PHP=pgsql

post-extract:
	${RM} -R ${WRKSRC}/.github
	${RM} ${WRKSRC}/.gitmessage
	${RM} ${WRKSRC}/.stickler.yml
	${RM} ${WRKSRC}/.php-cs-fixer.dist.php
	${RM} ${WRKSRC}/.phpcs.xml.dist
	${RM} ${WRKSRC}/.pre-commit-config.yaml

do-install:
	${MKDIR} ${STAGEDIR}/${WWWDIR}
	@cd ${WRKSRC} && ${COPYTREE_SHARE} . ${STAGEDIR}/${WWWDIR}

.include <bsd.port.mk>
