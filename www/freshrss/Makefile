PORTNAME=	freshrss
DISTVERSION=	1.31.1
CATEGORIES=	www
PKGNAMESUFFIX=	${PHP_PKGNAMESUFFIX}

MAINTAINER=	longros@FreeBSD.org
COMMENT=	Self-hosted RSS and Atom feed aggregator
WWW=		https://freshrss.org/

LICENSE=	AGPL-3.0-only
LICENSE_FILE=	${WRKSRC}/LICENSE.txt

USES=		php:cli,web,flavors shebangfix

USE_GITHUB=	yes
GH_ACCOUNT=	FreshRSS
GH_PROJECT=	FreshRSS

USE_PHP=	ctype curl dom fileinfo filter gmp intl mbstring opcache pdo \
		pdo_sqlite session simplexml xml xmlreader zip zlib

NO_ARCH=	yes
NO_BUILD=	yes

SHEBANG_GLOB=	*.php

SUB_FILES=	constants.local.php httpd-freshrss.conf pkg-message
SUB_LIST=	DATADIR=${DATADIR} \
		FRESHRSSDIR=${FRESHRSSDIR} \
		WWWDIR=${WWWDIR} \
		WWWGRP=${WWWGRP} \
		WWWOWN=${WWWOWN}

PLIST_SUB=	FRESHRSSDIR=${FRESHRSSDIR} \
		WWWGRP=${WWWGRP} \
		WWWOWN=${WWWOWN}

FRESHRSSDIR=	/var/db/${PORTNAME}

OPTIONS_DEFINE=	MYSQL PGSQL

MYSQL_USE=	PHP=pdo_mysql
PGSQL_USE=	PHP=pdo_pgsql

do-install:
	@${MKDIR} ${STAGEDIR}${WWWDIR} ${STAGEDIR}${DATADIR}
	(cd ${WRKSRC} && ${COPYTREE_SHARE} "app lib p extensions \
		constants.php index.php index.html config.default.php \
		config-user.default.php force-https.default.txt \
		opml.default.xml" ${STAGEDIR}${WWWDIR})
	(cd ${WRKSRC} && ${COPYTREE_BIN} "cli" ${STAGEDIR}${WWWDIR} \
		"! -name translation-update.sh")
	${INSTALL_DATA} ${WRKDIR}/constants.local.php ${STAGEDIR}${WWWDIR}
	${INSTALL_DATA} ${WRKDIR}/httpd-freshrss.conf ${STAGEDIR}${DATADIR}
	@${MKDIR} ${STAGEDIR}${FRESHRSSDIR}/cache \
		${STAGEDIR}${FRESHRSSDIR}/extensions-data \
		${STAGEDIR}${FRESHRSSDIR}/favicons \
		${STAGEDIR}${FRESHRSSDIR}/fever \
		${STAGEDIR}${FRESHRSSDIR}/PubSubHubbub/feeds \
		${STAGEDIR}${FRESHRSSDIR}/PubSubHubbub/keys \
		${STAGEDIR}${FRESHRSSDIR}/Retry-After \
		${STAGEDIR}${FRESHRSSDIR}/tokens \
		${STAGEDIR}${FRESHRSSDIR}/users/_

.include <bsd.port.mk>
