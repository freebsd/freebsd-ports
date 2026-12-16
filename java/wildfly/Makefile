PORTNAME=	wildfly
DISTVERSION=	42.0.1
CATEGORIES=	java www
MASTER_SITES=	https://github.com/${PORTNAME}/${PORTNAME}/releases/download/${WILDFLY_VERSION}/
DISTNAME=	wildfly-${WILDFLY_VERSION}

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	Replacement for JBoss Application Server
WWW=		https://wildfly.org/

LICENSE=	Apache-2.0 CC-BY-2.5 CPL-1.0 EPL-1.0 EPL-2.0 \
		GPL-2.0-only Classpath-exception-2.0 LGPL-2.0-or-later \
		LGPL-2.1-only LGPL-2.1-or-later
LICENSE_COMB=	multi
LICENSE_FILE_Apache-2.0=	${WRKSRC}/LICENSE.txt
LICENSE_FILE_CC-BY-2.5=	${WRKDIR}/CC-BY-2.5
LICENSE_FILE_CPL-1.0=	${WRKDIR}/CPL-1.0
LICENSE_FILE_EPL-1.0=	${WRKDIR}/EPL-1.0
LICENSE_FILE_EPL-2.0=	${WRKDIR}/EPL-2.0
LICENSE_FILE_GPL-2.0-only=	${WRKDIR}/GPL-2.0-only
LICENSE_FILE_Classpath-exception-2.0=	${WRKDIR}/GPL-2.0-only
LICENSE_FILE_LGPL-2.0-or-later=	${WRKDIR}/LGPL-2.0-or-later
LICENSE_FILE_LGPL-2.1-only=	${WRKDIR}/LGPL-2.1-only
LICENSE_FILE_LGPL-2.1-or-later=	${WRKDIR}/LGPL-2.1-or-later

USES=		cpe java
JAVA_VERSION=	21+
USE_RC_SUBR=	wildfly

CPE_VENDOR=	redhat

NO_BUILD=	yes
SUB_FILES=	pkg-message
SUB_LIST=	APP_SHORTNAME=${PORTNAME} \
		LOG_DIR=${LOG_DIR} \
		USER=${USERS} \
		GROUP=${GROUPS} \
		PID_FILE=${PID_FILE} \
		APP_HOME=${PREFIX}/${PORTNAME}

USERS=		www
GROUPS=		www

PLIST_SUB=	APP_HOME=${PORTNAME}

VAR_DIR?=	/var
LOG_DIR?=	${VAR_DIR}/log/${PORTNAME}
PID_FILE=	${VAR_DIR}/run/${PORTNAME}.pid
WILDFLY_VERSION=${DISTVERSION}.Final

CONFIG_FILES=	appclient/configuration/appclient.xml \
		appclient/configuration/logging.properties \
		domain/configuration/application-roles.properties \
		domain/configuration/application-users.properties \
		domain/configuration/default-server-logging.properties \
		domain/configuration/domain.xml \
		domain/configuration/host-primary.xml \
		domain/configuration/host-secondary.xml \
		domain/configuration/host.xml \
		domain/configuration/logging.properties \
		domain/configuration/mgmt-groups.properties \
		domain/configuration/mgmt-users.properties \
		standalone/configuration/application-roles.properties \
		standalone/configuration/application-users.properties \
		standalone/configuration/logging.properties \
		standalone/configuration/mgmt-groups.properties \
		standalone/configuration/mgmt-users.properties \
		standalone/configuration/standalone-full-ha.xml \
		standalone/configuration/standalone-full.xml \
		standalone/configuration/standalone-ha.xml \
		standalone/configuration/standalone.xml

post-extract:
	${CP} "${WRKSRC}/docs/licenses/creative commons attribution 2.5.html" ${WRKDIR}/CC-BY-2.5
	${CP} "${WRKSRC}/docs/licenses/common public license 1.0.txt" ${WRKDIR}/CPL-1.0
	${CP} "${WRKSRC}/docs/licenses/eclipse public license 1.0.txt" ${WRKDIR}/EPL-1.0
	${CP} "${WRKSRC}/docs/licenses/eclipse public license 2.0.txt" ${WRKDIR}/EPL-2.0
	${CP} "${WRKSRC}/docs/licenses/gnu general public license v2.0 only, with classpath exception.txt" ${WRKDIR}/GPL-2.0-only
	${CP} "${WRKSRC}/docs/licenses/gnu library general public license v2 only.txt" ${WRKDIR}/LGPL-2.0-or-later
	${CP} "${WRKSRC}/docs/licenses/gnu lesser general public license v2.1 only.txt" ${WRKDIR}/LGPL-2.1-only
	${CP} "${WRKSRC}/docs/licenses/gnu lesser general public license v2.1 or later.txt" ${WRKDIR}/LGPL-2.1-or-later
	${RM} ${WRKSRC}/bin/add-user.sh.orig
	${RM} ${WRKSRC}/bin/*.bat
	${RM} ${WRKSRC}/bin/*.ps1
	${RM} -r ${WRKSRC}/bin/service
	${RM} -r ${WRKSRC}/bin/init.d

do-install:
	${MKDIR} ${STAGEDIR}${PREFIX}/${PORTNAME}
	(cd ${WRKSRC} && ${COPYTREE_SHARE} . ${STAGEDIR}${PREFIX}/${PORTNAME})
	${RM} -rf ${STAGEDIR}${PREFIX}/${PORTNAME}/.installation
.for FILE in ${CONFIG_FILES}
	${MV} ${STAGEDIR}${PREFIX}/${PORTNAME}/${FILE} \
		${STAGEDIR}${PREFIX}/${PORTNAME}/${FILE}.sample
.endfor
	@${FIND} -s ${STAGEDIR}${PREFIX}/${PORTNAME} -not -type d | ${SORT} | \
		${SED} -e 's#^${STAGEDIR}${PREFIX}/##' | \
		${SED} -E -e '/sample$$/ s#^#@sample #' | \
		${SED} -E -e '/bin\/.*sh$$/ s#^#@(,,755) #'>> ${TMPPLIST}
	@${FIND} -s ${STAGEDIR}${PREFIX}/${PORTNAME} -type d | ${SORT} | \
		${SED} -e 's#^${STAGEDIR}${PREFIX}/#@dir #' >> ${TMPPLIST}

.include <bsd.port.mk>
