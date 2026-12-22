PORTNAME=	heimdall-dashboard
DISTVERSIONPREFIX=	v
DISTVERSION=	2.8.7
CATEGORIES=	www
PKGNAMESUFFIX=	${PHP_PKGNAMESUFFIX}

MAINTAINER=	joneum@FreeBSD.org
COMMENT=	Application dashboard and launcher
WWW=		https://github.com/linuxserver/Heimdall

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		cpe php:flavors,web
CPE_VENDOR=	linuxserver
CPE_PRODUCT=	heimdall_application_dashboard
USE_GITHUB=	yes
GH_ACCOUNT=	linuxserver
GH_PROJECT=	Heimdall
USE_PHP=	ctype curl dom fileinfo filter intl mbstring pdo pdo_sqlite \
		session simplexml tokenizer zip
IGNORE_WITH_PHP=	82 83

NO_ARCH=	yes
NO_BUILD=	yes

SUB_FILES=	pkg-message
SUB_LIST=	DBDIR=${_DBDIR}

_DBDIR=		/var/db/${PORTNAME}
_STORAGE=	app app/public framework framework/cache framework/sessions \
		framework/testing framework/views logs

do-install:
	${MKDIR} ${STAGEDIR}${WWWDIR}/app/SupportedApps ${STAGEDIR}${DATADIR}
	cd ${WRKSRC} && ${COPYTREE_SHARE} "app bootstrap config css database lang public resources routes vendor" ${STAGEDIR}${WWWDIR}
	cd ${WRKSRC} && ${INSTALL_DATA} .env.example LICENSE composer.json ${STAGEDIR}${WWWDIR}
	${INSTALL_SCRIPT} ${WRKSRC}/artisan ${STAGEDIR}${WWWDIR}
	${INSTALL_DATA} ${WRKSRC}/storage/app/searchproviders.yaml ${WRKSRC}/storage/app/supportedapps.json ${STAGEDIR}${DATADIR}
	${LN} -s ../storage/app/public ${STAGEDIR}${WWWDIR}/public/storage
	${MKDIR} ${_STORAGE:S|^|${STAGEDIR}${_DBDIR}/storage/|}
	${RLN} ${STAGEDIR}${_DBDIR}/storage ${STAGEDIR}${WWWDIR}/storage

post-install:
	${FIND} ${STAGEDIR}${WWWDIR} \( -name .gitignore -or -name '*.orig' \) -delete
	${FIND} ${STAGEDIR}${WWWDIR} -not -type d | ${SORT} | \
		${SED} -e 's#^${STAGEDIR}${PREFIX}/##' | \
		${GREP} -v -e '/\.env\.example$$' >> ${TMPPLIST}
	${ECHO_CMD} "@sample(${WWWOWN},${WWWGRP},0640) ${WWWDIR_REL}/.env.example ${WWWDIR_REL}/.env" >> ${TMPPLIST}
	${ECHO_CMD} "@dir(${WWWOWN},${WWWGRP},0755) ${WWWDIR_REL}/app/SupportedApps" >> ${TMPPLIST}
	${ECHO_CMD} "@dir(${WWWOWN},${WWWGRP},0755) ${WWWDIR_REL}/bootstrap/cache" >> ${TMPPLIST}
	${ECHO_CMD} "@dir(${WWWOWN},${WWWGRP},0755) ${_DBDIR}" >> ${TMPPLIST}
	${ECHO_CMD} "@dir(${WWWOWN},${WWWGRP},0755) ${_DBDIR}/storage" >> ${TMPPLIST}
.for d in ${_STORAGE}
	${ECHO_CMD} "@dir(${WWWOWN},${WWWGRP},0755) ${_DBDIR}/storage/${d}" >> ${TMPPLIST}
.endfor
	${ECHO_CMD} "@sample ${DATADIR_REL}/searchproviders.yaml ${_DBDIR}/storage/app/searchproviders.yaml" >> ${TMPPLIST}
	${ECHO_CMD} "@sample(${WWWOWN},${WWWGRP},0644) ${DATADIR_REL}/supportedapps.json ${_DBDIR}/storage/app/supportedapps.json" >> ${TMPPLIST}
	${ECHO_CMD} "@preunexec rm -f %D/${WWWDIR_REL}/bootstrap/cache/*.php ${_DBDIR}/storage/framework/views/*.php" >> ${TMPPLIST}

.include <bsd.port.mk>
