PORTNAME=	jvmtop
DISTVERSION=	0.9.0
PORTREVISION=	1
CATEGORIES=	sysutils java
MASTER_SITES=	LOCAL/ronald:source2
DISTFILES=	jvmtop-maven-repository-${GH_ACCOUNT}-${MAVEN_REPO_VERSION}.tar.gz:source2
EXTRACT_ONLY=	${DISTNAME}${EXTRACT_SUFX}

MAINTAINER=	jgh@FreeBSD.org
COMMENT=	Lightweight console application to monitor running jvms
WWW=		https://github.com/MOschIT/jvmtop

LICENSE=	GPLv2

BUILD_DEPENDS=	maven39>0:devel/maven39

USES=		java
USE_GITHUB=	yes
GH_ACCOUNT=	MOschIT

NO_ARCH=	yes
SUB_FILES=	${PORTNAME}.sh
SUB_LIST=	JAVA_HOME=${JAVA_HOME}

PLIST_FILES=	${JAVAJARDIR}/${PORTNAME}.jar \
		${JAVAJARDIR}/lib/jopt-simple-4.5.jar \
		bin/${PORTNAME}

MAVEN_REPO_VERSION=	1

post-extract:
	@${TAR} -xf ${DISTDIR}/jvmtop-maven-repository-${GH_ACCOUNT}-${MAVEN_REPO_VERSION}.tar.gz -C ${WRKSRC}

do-build:
	cd ${WRKSRC} && JAVA_HOME=${JAVA_HOME} ${LOCALBASE}/bin/mvn -e --offline -Dmaven.repo.local=.m2/repository install

do-install:
	@${MKDIR} ${STAGEDIR}${JAVAJARDIR}
	@${MKDIR} ${STAGEDIR}${JAVAJARDIR}/lib
	${INSTALL_DATA} ${WRKSRC}/target/${PORTNAME}-${DISTVERSION}.jar ${STAGEDIR}${JAVAJARDIR}/${PORTNAME}.jar
	${INSTALL_DATA} ${WRKSRC}/target/lib/jopt-simple-4.5.jar ${STAGEDIR}${JAVAJARDIR}/lib/
	${INSTALL_SCRIPT} ${WRKDIR}/${PORTNAME}.sh ${STAGEDIR}${PREFIX}/bin/${PORTNAME}

.include <bsd.port.mk>
