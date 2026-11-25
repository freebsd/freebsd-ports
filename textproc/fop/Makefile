PORTNAME=	fop
DISTVERSION=	2.12
CATEGORIES=	textproc java
MASTER_SITES=	APACHE/xmlgraphics/fop/binaries/:fop \
		SF/offo/offo-hyphenation/2.2:hyph \
		https://archive.apache.org/dist/xmlgraphics/fop/binaries/
DISTNAME=	${PORTNAME}-${PORTVERSION}-bin
DISTFILES=	${DISTNAME}.tar.gz:fop offo-hyphenation.zip:hyph
EXTRACT_ONLY=	${DISTNAME}.tar.gz

MAINTAINER=	ports@FreeBSD.org
COMMENT=	Print formatter driven by XSL formatting
WWW=		https://xmlgraphics.apache.org/fop/

LICENSE=	APACHE20
LICENSE_FILE=	${WRKSRC}/LICENSE

EXTRACT_DEPENDS=	${UNZIP_CMD}:archivers/unzip

USES=		cpe java:run

CPE_VENDOR=	apache
CPE_PRODUCT=	formatting_objects_processor

DATADIR=	${JAVASHAREDIR}/${PORTNAME}
PORTDOCS=	*
PORTEXAMPLES=	*
NO_ARCH=	yes
NO_BUILD=	yes

BUILD_WRKSRC=	${WRKSRC}/fop
WRKSRC=		${WRKDIR}/${DISTNAME:S/-bin//}
PLIST_SUB=	VER=${PORTVERSION}

JARS=		fop fop-core fop-events fop-util

OPTIONS_DEFINE=	DOCS EXAMPLES

post-extract:
	@${MKDIR} ${BUILD_WRKSRC}/hyph
	cd ${WRKDIR} && ${UNZIP_CMD} ${DISTDIR}/offo-hyphenation.zip
	${CP} ${WRKDIR}/offo-hyphenation/hyph/*.xml ${BUILD_WRKSRC}/hyph

do-install:
.for d in build conf lib
	@${MKDIR} ${STAGEDIR}${DATADIR}/${d}
.endfor
	cd ${BUILD_WRKSRC} && \
	    ${INSTALL_DATA} build/*.jar ${STAGEDIR}${DATADIR}/build && \
	    ${INSTALL_DATA} lib/*.jar lib/README.txt ${STAGEDIR}${DATADIR}/lib && \
	    ${INSTALL_DATA} conf/fop.xconf ${STAGEDIR}${DATADIR}/conf && \
	    ${COPYTREE_SHARE} hyph ${STAGEDIR}${DATADIR}
	${INSTALL_SCRIPT} ${BUILD_WRKSRC}/${PORTNAME} ${STAGEDIR}${DATADIR}
	${LN} -s ../${DATADIR_REL}/${PORTNAME} ${STAGEDIR}${PREFIX}/bin/${PORTNAME}

do-install-DOCS-on:
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
	cd ${WRKSRC} && ${INSTALL_DATA} README NOTICE KEYS ${STAGEDIR}${DOCSDIR}
	cd ${WRKSRC} && ${COPYTREE_SHARE} javadocs ${STAGEDIR}${DOCSDIR}

do-install-EXAMPLES-on:
	@${MKDIR} ${STAGEDIR}${EXAMPLESDIR}
	cd ${BUILD_WRKSRC}/examples &&	\
		${COPYTREE_SHARE} . ${STAGEDIR}${EXAMPLESDIR}

post-install:
	@${MKDIR} ${STAGEDIR}${JAVAJARDIR}
.for j in ${JARS}
	${RLN} ${STAGEDIR}${DATADIR}/build/${j}-${PORTVERSION}.jar	\
		${STAGEDIR}${JAVAJARDIR}/${j}.jar
.endfor
	${RLN} ${STAGEDIR}${DATADIR}/build/fop-${PORTVERSION}.jar	\
		${STAGEDIR}${DATADIR}/build/fop.jar

.include <bsd.port.mk>
