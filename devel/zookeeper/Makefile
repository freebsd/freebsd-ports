PORTNAME=	zookeeper
PORTVERSION=	3.9.7
CATEGORIES=	devel java
MASTER_SITES=	APACHE/${PORTNAME}/${PORTNAME}-${PORTVERSION}
DISTNAME=	apache-${PORTNAME}-${PORTVERSION}-bin

MAINTAINER=	ports@FreeBSD.org
COMMENT=	Coordination Service for Distributed Applications
WWW=		https://zookeeper.apache.org/

LICENSE=	APACHE20

RUN_DEPENDS=	libzookeeper>=${PORTVERSION}:devel/libzookeeper

USES=		cpe java
CPE_VENDOR=	apache
USE_RC_SUBR=	zookeeper

DATADIR=	${JAVASHAREDIR}/${PORTNAME}
NO_ARCH=	yes
NO_BUILD=	yes
SUB_FILES=	zkCli.sh
SUB_LIST=	JAVA=${JAVA} \
		ZOOKEEPER_GROUP=${ZOOKEEPER_GROUP} \
		ZOOKEEPER_LOGDIR=${ZOOKEEPER_LOGDIR} \
		ZOOKEEPER_USER=${ZOOKEEPER_USER}

ZOOKEEPER_CONFS=		configuration.xsl zoo.cfg
ZOOKEEPER_USER?=		zookeeper
ZOOKEEPER_GROUP?=		zookeeper
ZOOKEEPER_DBDIR?=		/var/db/zookeeper
ZOOKEEPER_LOGDIR?=		/var/log/zookeeper

USERS=		${ZOOKEEPER_USER}
GROUPS=		${ZOOKEEPER_GROUP}

PLIST_SUB=	PORTVERSION=${PORTVERSION} \
		ZOOKEEPER_DBDIR=${ZOOKEEPER_DBDIR} \
		ZOOKEEPER_GROUP=${ZOOKEEPER_GROUP} \
		ZOOKEEPER_LOGDIR=${ZOOKEEPER_LOGDIR} \
		ZOOKEEPER_USER=${ZOOKEEPER_USER}
PORTDOCS=	*

OPTIONS_DEFINE=	DOCS LOG4J2
OPTIONS_SUB=	yes

LOG4J2_DESC=		Use log4j-2 instead Logback
LOG4J2_RUN_DEPENDS=	${JAVAJARDIR}/log4j-slf4j2-impl.jar:devel/apache-log4j2
LOG4J2_JARS=		log4j-api.jar log4j-core.jar log4j-slf4j2-impl.jar

post-extract:
	@${REINPLACE_CMD} "/dataDir/s|=.*|=${ZOOKEEPER_DBDIR}|" ${WRKDIR}/${DISTNAME}/conf/zoo_sample.cfg
	@${MV} ${WRKDIR}/${DISTNAME}/conf/zoo_sample.cfg ${WRKDIR}/${DISTNAME}/conf/zoo.cfg

do-install:
	@${MKDIR} ${STAGEDIR}${ETCDIR}
.for f in ${ZOOKEEPER_CONFS}
	${INSTALL_DATA} ${WRKDIR}/${DISTNAME}/conf/${f} ${STAGEDIR}${ETCDIR}/${f}.sample
.endfor
	@${MKDIR} ${STAGEDIR}${DATADIR}
	(cd ${WRKSRC}/lib && ${COPYTREE_SHARE} . ${STAGEDIR}${DATADIR} "-name *\.jar")
	${INSTALL_SCRIPT} ${WRKDIR}/zkCli.sh ${STAGEDIR}${PREFIX}/bin/
	${MKDIR} ${STAGEDIR}${ZOOKEEPER_LOGDIR}
	${MKDIR} ${STAGEDIR}${ZOOKEEPER_DBDIR}

do-install-DOCS-on:
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
	@(cd ${WRKDIR}/${DISTNAME}/docs && \
	${TAR} -cf - . | ${TAR} -xf - -C ${STAGEDIR}${DOCSDIR})

do-install-LOG4J2-on:
	${RM} ${STAGEDIR}${DATADIR}/logback-*
.for f in ${LOG4J2_JARS}
	${LN} -s ${JAVAJARDIR}/${f} ${STAGEDIR}${DATADIR}/${f}
.endfor
	${INSTALL_DATA} ${FILESDIR}/log4j2.properties ${STAGEDIR}${ETCDIR}/log4j2.properties.sample

do-install-LOG4J2-off:
	${INSTALL_DATA} ${WRKDIR}/${DISTNAME}/conf/logback.xml ${STAGEDIR}${ETCDIR}/logback.xml.sample

.include <bsd.port.mk>
