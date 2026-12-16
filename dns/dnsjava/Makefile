PORTNAME=	dnsjava
DISTVERSION=	3.7.1
CATEGORIES=	dns java
MASTER_SITES=	https://repo1.maven.org/maven2/${PORTNAME}/${PORTNAME}/${DISTVERSION}/
EXTRACT_SUFX=	.jar
EXTRACT_ONLY=

MAINTAINER=	ports@FreeBSD.org
COMMENT=	Implementation of DNS in Java
WWW=		https://github.com/dnsjava/dnsjava/

LICENSE=	BSD3CLAUSE

RUN_DEPENDS=	${JAVALIBDIR}/slf4j-api.jar:devel/slf4j

USES=		java:build

NO_ARCH=	yes

PLIST_FILES=	${JAVAJARDIR}/${PORTNAME}.jar

do-build:
# dummy, just copies the distfile during install

do-install:
	@${MKDIR} ${STAGEDIR}${JAVAJARDIR}
	${INSTALL_DATA} ${DISTDIR}/${PORTNAME}-${DISTVERSION}.jar \
		${STAGEDIR}${JAVAJARDIR}/${PORTNAME}.jar

.include <bsd.port.mk>
