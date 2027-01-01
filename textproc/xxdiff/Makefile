PORTNAME=	xxdiff
PORTREVISION=	1
CATEGORIES=	textproc
PKGNAMEPREFIX=	qt6-

MAINTAINER=	fuz@FreeBSD.org
COMMENT=	Graphical file and directories comparator and merge tool
WWW=		http://furius.ca/xxdiff/

LICENSE=	GPLv2
LICENSE_FILE=	${WRKSRC}/COPYING

USES=		bison gl gmake qt:6
USE_GL=		gl
USE_QT=		base

BUILD_WRKSRC=	${WRKSRC}/src

PLIST_FILES=	bin/xxdiff
PORTDOCS=	*

OPTIONS_DEFINE=	DOCS

pre-build:
	@(cd ${BUILD_WRKSRC} && ${SETENV} ${MAKE_ENV} QMAKE=${QMAKE} \
		${MAKE_CMD} -f Makefile.bootstrap ${MAKE_ARGS} Makefile)

do-install:
	${INSTALL_PROGRAM} ${WRKSRC}/bin/xxdiff ${STAGEDIR}${PREFIX}/bin

do-install-DOCS-on:
	cd ${WRKSRC}/doc && ${COPYTREE_SHARE} "${PORTDOCS} ! -name Makefile" \
		${STAGEDIR}/${DOCSDIR}

.include "Makefile.master"
