PORTNAME=	istack-commons-runtime
DISTVERSION=	4.2.0
CATEGORIES=	devel java
MASTER_SITES=	https://repo1.maven.org/maven2/com/sun/istack/istack-commons-runtime/${PORTVERSION}/
EXTRACT_SUFX=	.jar
EXTRACT_ONLY=	#

MAINTAINER=	thierry@FreeBSD.org
COMMENT=	Istack Common Utility Code Runtime
WWW=		https://projects.eclipse.org/projects/ee4j

LICENSE=	EPL-1.0

RUN_DEPENDS=	${JAVALIBDIR}/jakarta.activation-api.jar:devel/jakarta-activation-api

USES=		java:run

NO_ARCH=	yes
NO_BUILD=	yes

PLIST_FILES=	%%JAVAJARDIR%%/${PORTNAME}-${PORTVERSION}.jar	\
		%%JAVAJARDIR%%/${PORTNAME}.jar

do-install:
	${MKDIR} ${STAGEDIR}${JAVAJARDIR}
	${INSTALL_DATA} ${DISTDIR}/${DISTFILES} ${STAGEDIR}${JAVAJARDIR}
	${RLN} ${STAGEDIR}${JAVAJARDIR}/${DISTFILES}	\
		${STAGEDIR}${JAVAJARDIR}/${PORTNAME}.jar

.include <bsd.port.mk>
