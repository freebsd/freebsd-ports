PORTNAME=	httpcore
DISTVERSION=	4.4.16
CATEGORIES=	www java
MASTER_SITES=	APACHE/httpcomponents/${PORTNAME}/binary
DISTNAME=	httpcomponents-core-${DISTVERSION}-bin

MAINTAINER=	ports@FreeBSD.org
COMMENT=	Java components implementing the base HTTP protocol
WWW=		https://hc.apache.org/httpcomponents-core-4.4.x/

LICENSE=	APACHE20

RUN_DEPENDS=	${JAVALIBDIR}/commons-cli.jar:java/apache-commons-cli

USES=		java

NO_ARCH=	yes
NO_BUILD=	yes

NO_WRKSUBDIR=	yes

PLIST_FILES=	${JAVAJARDIR}/${PORTNAME}.jar \
		${JAVAJARDIR}/${PORTNAME}-ab.jar \
		${JAVAJARDIR}/${PORTNAME}-nio.jar
PORTDOCS=	RELEASE_NOTES.txt

OPTIONS_DEFINE=	DOCS

do-install:
	${MKDIR} ${STAGEDIR}${JAVAJARDIR}
.for j in ${PORTNAME} ${PORTNAME}-ab ${PORTNAME}-nio
	${INSTALL_DATA} ${WRKSRC}/lib/${j}-${DISTVERSION}.jar \
		${STAGEDIR}${JAVAJARDIR}/${j}.jar
.endfor

do-install-DOCS-on:
	${MKDIR} ${STAGEDIR}${DOCSDIR}
	${INSTALL_DATA} ${WRKSRC}/RELEASE_NOTES.txt ${STAGEDIR}${DOCSDIR}

.include <bsd.port.mk>
