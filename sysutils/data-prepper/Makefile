PORTNAME=	data-prepper
DISTVERSION=	2.17.1
DISTVERSIONSUFFIX=	-linux-${DATA_PREPPER_ARCH}
CATEGORIES=	sysutils java
MASTER_SITES=	https://artifacts.opensearch.org/${PORTNAME}/${DISTVERSION}/
DISTNAME=	opensearch-${PORTNAME}-jdk-${DISTVERSIONFULL}

MAINTAINER=	opensearch@FreeBSD.org
COMMENT=	Server-side data collector for OpenSearch
WWW=		https://opensearch.org

LICENSE=	APACHE20

ONLY_FOR_ARCHS=	aarch64 amd64 powerpc64 powerpc64le

RUN_DEPENDS=	bash>0:shells/bash

USES=		cpe java shebangfix
JAVA_VERSION=	17+
USE_RC_SUBR=	${PORTNAME}

SHEBANG_FILES=	bin/data-prepper

NO_BUILD=	yes
SUB_FILES=	data-prepper pkg-message
SUB_LIST=	JAVA_HOME=${JAVA_HOME} \
		SEARCHUSER=${SEARCHUSER} \
		SEARCHGROUP=${SEARCHGROUP}

BINS=		data-prepper
CONFIG_FILES=	data-prepper-config.yaml log4j2-rolling.properties

SEARCHUSER=	opensearch
SEARCHGROUP=	${SEARCHUSER}
USERS=		${SEARCHUSER}
GROUPS=		${SEARCHGROUP}

# The archives differ only in the bundled JDK, which is not installed
DATA_PREPPER_ARCH?=	${ARCH:S|aarch64|arm64|:S|amd64|x64|:C|^powerpc64.*|x64|}

do-install:
	${MKDIR} ${STAGEDIR}${ETCDIR}
.for f in ${CONFIG_FILES}
	${INSTALL} ${WRKSRC}/config/${f} ${STAGEDIR}${ETCDIR}/${f}.sample
.endfor
	${MKDIR} ${STAGEDIR}${DATADIR}/bin
.for f in ${BINS}
	${INSTALL_SCRIPT} ${WRKSRC}/bin/${f} ${STAGEDIR}${DATADIR}/bin
.endfor
	${MKDIR} ${STAGEDIR}${EXAMPLESDIR}
	(cd ${WRKSRC}/examples && ${COPYTREE_SHARE} . ${STAGEDIR}${EXAMPLESDIR}/)
	${MKDIR} ${STAGEDIR}${DATADIR}/lib
	${MKDIR} ${STAGEDIR}${DATADIR}/pipelines
	(cd ${WRKSRC}/ && ${COPYTREE_SHARE} "lib pipelines" ${STAGEDIR}${DATADIR}/)
	${RLN} ${STAGEDIR}${ETCDIR} ${STAGEDIR}${DATADIR}/config

.include <bsd.port.mk>
