PORTNAME=	fcode-utils
PORTVERSION=	1.4.0
DISTVERSIONPREFIX=	v
CATEGORIES=	sysutils

MAINTAINER=	pkubaj@FreeBSD.org
COMMENT=	Utilities to process FCODE, OpenFirmware's byte code
WWW=		https://www.openfirmware.info/FCODE_suite.html

LICENSE=	GPLv2 CPL-1.0
LICENSE_COMB=	multi
LICENSE_FILE_GPLv2=	${WRKSRC}/COPYING

TEST_DEPENDS=	bash:shells/bash

USES=		gmake
USE_GITHUB=	yes
GH_ACCOUNT=	openbios

MAKE_ARGS=	prefix=${PREFIX} \
		STRIP=${STRIP_CMD}
TEST_TARGET=	check

PLIST_FILES=	bin/detok \
		bin/dump-mac-rom \
		bin/dump-pci-rom \
		bin/macrom \
		bin/romheaders \
		bin/toke \
		share/man/man1/detok.1.gz \
		share/man/man1/dump-mac-rom.1.gz \
		share/man/man1/dump-pci-rom.1.gz \
		share/man/man1/macrom.1.gz \
		share/man/man1/romheaders.1.gz \
		share/man/man1/toke.1.gz
PORTDATA=	localvalues
PORTDOCS=	detok.html localvalues.html toke.html workbook.css
PORTEXAMPLES=	*

OPTIONS_DEFINE=	DOCS EXAMPLES

post-install:
	@${MKDIR} ${STAGEDIR}${DATADIR}
	cd ${WRKSRC} && ${COPYTREE_SHARE} localvalues ${STAGEDIR}${DATADIR}

post-install-DOCS-on:
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
	cd ${WRKSRC}/documentation && \
		${INSTALL_DATA} ${PORTDOCS} ${STAGEDIR}${DOCSDIR}

post-install-EXAMPLES-on:
	@${MKDIR} ${STAGEDIR}${EXAMPLESDIR}
	cd ${WRKSRC}/toke/examples && \
		${COPYTREE_SHARE} . ${STAGEDIR}${EXAMPLESDIR}

.include <bsd.port.mk>
