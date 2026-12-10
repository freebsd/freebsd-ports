PORTNAME=	httpclient
DISTVERSION=	4.5.14
CATEGORIES=	www java
MASTER_SITES=	APACHE/httpcomponents/${PORTNAME}/binary
DISTNAME=	httpcomponents-client-${DISTVERSION}-bin

MAINTAINER=	ale@FreeBSD.org
COMMENT=	Java components implementing an advanced HTTP client
WWW=		https://hc.apache.org/httpcomponents-client-4.5.x/

LICENSE=	APACHE20
LICENSE_FILE=	${WRKSRC}/LICENSE.txt

RUN_DEPENDS=	${JAVALIBDIR}/commons-codec.jar:java/apache-commons-codec \
		${JAVALIBDIR}/commons-logging.jar:java/apache-commons-logging \
		${JAVALIBDIR}/httpcore.jar:www/httpcore

USES=		cpe java
CPE_VENDOR=	apache
CPE_PRODUCT=	commons-httpclient

NO_ARCH=	yes
NO_BUILD=	yes

NO_WRKSUBDIR=	yes

PLIST_FILES=	${JAVAJARDIR}/fluent-hc.jar \
		${JAVAJARDIR}/${PORTNAME}.jar \
		${JAVAJARDIR}/${PORTNAME}-cache.jar \
		${JAVAJARDIR}/httpmime.jar
PORTDOCS=	RELEASE_NOTES.txt

OPTIONS_DEFINE=	DOCS

do-install:
	${MKDIR} ${STAGEDIR}${JAVAJARDIR}
.for j in fluent-hc ${PORTNAME} ${PORTNAME}-cache httpmime
	${INSTALL_DATA} ${WRKSRC}/lib/${j}-${DISTVERSION}.jar \
		${STAGEDIR}${JAVAJARDIR}/${j}.jar
.endfor

do-install-DOCS-on:
	${MKDIR} ${STAGEDIR}${DOCSDIR}
	${INSTALL_DATA} ${WRKSRC}/RELEASE_NOTES.txt ${STAGEDIR}${DOCSDIR}

.include <bsd.port.mk>
