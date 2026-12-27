PORTNAME=	reportlab
DISTVERSION=	5.1.0
CATEGORIES=	print python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	Library to create PDF documents using the Python language
WWW=		https://www.reportlab.com/

LICENSE=	BSD-3-Clause Bitstream-Vera GPL-2.0-or-later OFL-1.1 \
		LicenseRef-Calligra
LICENSE_COMB=	multi
LICENSE_NAME_LicenseRef-Calligra=	Calligra Font License
LICENSE_TEXT_LicenseRef-Calligra=	Copyright 1992 Peter Vanroose, 1999 S. Dachian. You may freely use, modify and/or distribute this file, as long as this copyright notice is retained
LICENSE_FILE_BSD-3-Clause=	${WRKSRC}/LICENSE
LICENSE_FILE_Bitstream-Vera=	${WRKSRC}/src/reportlab/fonts/bitstream-vera-license.txt
LICENSE_FILE_GPL-2.0-or-later=	${WRKSRC}/src/reportlab/fonts/DarkGarden-copying-gpl.txt
LICENSE_PERMS_LicenseRef-Calligra=	dist-mirror dist-sell pkg-mirror pkg-sell auto-accept

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}setuptools>=0:devel/py-setuptools@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}wheel>=0:devel/py-wheel@${PY_FLAVOR}
RUN_DEPENDS=	${PY_PILLOW}

USES=		cpe python
USE_PYTHON=	autoplist pep517
PEP517_BUILD_CONFIG_SETTING=	--config-setting=--global-option=--no-download-t1-files

MAKE_ENV=	PACKAGE_PATH="${REPORTLABDIR}"

DOCSDIR=	${PREFIX}/share/doc/${PKGNAMEPREFIX}${PORTNAME}
NO_ARCH=	yes

REPORTLABDIR=	${PYTHONPREFIX_SITELIBDIR}/reportlab
PORTDOCS=	reportlab-userguide.pdf

OPTIONS_DEFINE=	CJK FREETYPE DOCS
OPTIONS_DEFAULT=CJK FREETYPE

CJK_DESC=	Adobe CMaps

CJK_RUN_DEPENDS=	${LOCALBASE}/share/fonts/adobe-cmaps/ac15/cid2code.txt:print/adobe-cmaps
FREETYPE_LIB_DEPENDS=	libfreetype.so:print/freetype2

post-patch-DOCS-on:
.for f in genAll.py userguide/genuserguide.py
	@${REINPLACE_CMD} -e 's|%%STAGEDIR%%|${STAGEDIR}|' \
			  -e 's|%%PYTHON_SITELIBDIR%%|${PYTHON_SITELIBDIR}|' \
				${WRKSRC}/docs/${f}
.endfor

post-install-DOCS-on:
	@cd ${WRKSRC}/docs && ${PYTHON_CMD} genAll.py
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
.for i in ${PORTDOCS}
	${INSTALL_DATA} ${WRKSRC}/docs/${i} ${STAGEDIR}${DOCSDIR}
.endfor

do-test:
	@(cd ${WRKSRC}/tests && ${SETENV} ${TEST_ENV} ${PYTHON_CMD} ./runAll.py)

.include <bsd.port.mk>
