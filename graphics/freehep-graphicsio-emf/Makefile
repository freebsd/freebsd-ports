PORTNAME=	freehep-graphicsio-emf
DISTVERSION=	2.4
CATEGORIES=	graphics java
MASTER_SITES=	https://repo1.maven.org/maven2/org/freehep/freehep-graphicsio-emf/${PORTVERSION}/
EXTRACT_SUFX=	.jar
EXTRACT_ONLY=	#

MAINTAINER=	thierry@FreeBSD.org
COMMENT=	FreeHEP Enhanced Metafile Format Driver
WWW=		https://java.freehep.org/

LICENSE=	APACHE20 LGPL21
LICENSE_COMB=	dual

RUN_DEPENDS=	${JAVALIBDIR}/freehep-graphics2d.jar:graphics/freehep-graphics2d \
		${JAVALIBDIR}/freehep-graphicsbase.jar:graphics/freehep-graphicsbase \
		${JAVALIBDIR}/freehep-graphicsio.jar:graphics/freehep-graphicsio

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
