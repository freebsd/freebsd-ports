PORTNAME=	freehep-io
DISTVERSION=	2.2.2
CATEGORIES=	science java
MASTER_SITES=	https://repo1.maven.org/maven2/org/freehep/freehep-io/${PORTVERSION}/
EXTRACT_SUFX=	.jar
EXTRACT_ONLY=	#

MAINTAINER=	thierry@FreeBSD.org
COMMENT=	FreeHEP IO extensions for java.io
WWW=		https://java.freehep.org/

LICENSE=	APACHE20 LGPL21
LICENSE_COMB=	dual

USES=		java:run

NO_ARCH=	yes
NO_BUILD=	yes

PLIST_FILES=	%%JAVAJARDIR%%/freehep-io-${PORTVERSION}.jar	\
		%%JAVAJARDIR%%/freehep-io.jar

do-install:
	${MKDIR} ${STAGEDIR}${JAVAJARDIR}
	${INSTALL_DATA} ${DISTDIR}/${DISTFILES} ${STAGEDIR}${JAVAJARDIR}
	${RLN} ${STAGEDIR}${JAVAJARDIR}/${DISTFILES}	\
		${STAGEDIR}${JAVAJARDIR}/${PORTNAME}.jar

.include <bsd.port.mk>
