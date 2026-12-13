PORTNAME=	bibtexconv
DISTVERSION=	2.2.7
CATEGORIES=	converters
MASTER_SITES=	https://www.nntb.no/~dreibh/bibtexconv/download/

MAINTAINER=	thomas.dreibholz@gmail.com
COMMENT=	BibTeX Converter
WWW=		https://www.nntb.no/~dreibh/bibtexconv/

LICENSE=	GPLv3+
LICENSE_FILE=	${WRKSRC}/COPYING

USES=		cmake:testing shebangfix tar:xz

SHEBANG_FILES=	src/bibtexconv-odt \
		src/get-author-url \
		src/ietf2bibtex

CMAKE_ARGS=		-DCMAKE_INSTALL_DOCDIR=${EXAMPLESDIR}
CMAKE_OFF=		BUILD_TESTING
CMAKE_TESTING_ARGS=	-DPYTHON3=${PYTHON_CMD} \
			-DCMAKE_CTEST_ARGUMENTS="--output-on-failure;-LE;network"

OPTIONS_DEFINE=		EXAMPLES
OPTIONS_DEFAULT=	${OPTIONS_DEFINE} ${OPTIONS_MULTI_MODULES}
OPTIONS_MULTI=		MODULES
OPTIONS_MULTI_MODULES=	BIBTEXCONV BIBTEXCONV_ODT IETF2BIBTEX
OPTIONS_SUB=		yes

BIBTEXCONV_DESC=	Build BibTeXConv
BIBTEXCONV_ODT_DESC=	Include BibTeXConv-ODT tool
IETF2BIBTEX_DESC=	Include IETF2BibTeX tool

BIBTEXCONV_LIB_DEPENDS=		libcurl.so:ftp/curl
BIBTEXCONV_RUN_DEPENDS=		pdfinfo:graphics/poppler-utils
BIBTEXCONV_TEST_DEPENDS=	bash:shells/bash \
				xmllint:textproc/libxml2
BIBTEXCONV_USES=		bison ssl
BIBTEXCONV_CMAKE_BOOL=		WITH_BIBTEXCONV

BIBTEXCONV_ODT_IMPLIES=		BIBTEXCONV
BIBTEXCONV_ODT_RUN_DEPENDS=	bash:shells/bash \
				getopt>=0:misc/getopt \
				zip:archivers/zip
BIBTEXCONV_ODT_CMAKE_BOOL=	WITH_BIBTEXCONV_ODT

EXAMPLES_CMAKE_BOOL=		WITH_EXAMPLES

IETF2BIBTEX_USES=		python:run
IETF2BIBTEX_USES_OFF=		python:test
IETF2BIBTEX_CMAKE_BOOL=		WITH_IETF2BIBTEX

# Remove trailing subdir from CMAKE_INSTALL_DOCDIR
post-patch:
	@${REINPLACE_CMD} -e 's|/examples||' \
		${WRKSRC}/src/CMakeLists.txt \
		${WRKSRC}/src/Images/CMakeLists.txt

.include <bsd.port.mk>
