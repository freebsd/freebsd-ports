PORTNAME=	suitecrm
DISTVERSION=	8.10.4
CATEGORIES=	www
MASTER_SITES=	https://suitecrm.com/download/168/suite810/571064/
DISTNAME=	${PORTNAME}-${DISTVERSION:S|.|-|g}

MAINTAINER=	wen@FreeBSD.org
COMMENT=	Open source Customer Relationship Management (CRM) software solution
WWW=		https://suitercrm.com/

LICENSE=	AGPLv3
LICENSE_FILE=	${WRKSRC}/LICENSE.txt

USES=		cpe php
CPE_VENDOR=	salesagility
USE_PHP=	curl ctype dom filter gd iconv imap intl ldap \
		mysqli pdo pdo_mysql posix session simplexml \
		soap sodium tokenizer xml mbstring xmlreader \
		xmlwriter zip zlib
IGNORE_WITH_PHP=	86

EXTRACT_AFTER_ARGS=	--exclude logs/legacy/suitecrm.log \
			--no-same-owner --no-same-permissions
NO_BUILD=	yes
SUB_FILES=	pkg-message
NO_WRKSUBDIR=	yes
PLIST=		${WRKDIR}/plist
CRMDIR=		www/suitecrm

pre-install:
	@${ECHO_CMD} "@owner ${WWWOWN}" >> ${PLIST}
	@${ECHO_CMD} "@group ${WWWGRP}" >> ${PLIST}
	@${FIND} -s -d ${WRKSRC} -type f \! -name '*.orig' | \
		${SED} "s?${WRKSRC}?${CRMDIR}?g" >> ${PLIST}
	@${FIND} -s -d ${WRKSRC} -type d | \
		${SED} "s?${WRKSRC}?@dir ${CRMDIR}?g" >> ${PLIST}
	@${ECHO_CMD} "@group" >> ${PLIST}
	@${ECHO_CMD} "@owner" >> ${PLIST}

do-install:
	@${MKDIR} ${STAGEDIR}/${WWWDIR}
	@(cd ${WRKSRC} && ${COPYTREE_SHARE} . ${STAGEDIR}/${WWWDIR} '! -name *.orig')

.include <bsd.port.mk>
