PORTNAME=	netperfmeter
DISTVERSION=	3.0.0
CATEGORIES=	benchmarks
MASTER_SITES=	https://www.nntb.no/~dreibh/netperfmeter/download/

MAINTAINER=	thomas.dreibholz@gmail.com
COMMENT=	Network Performance Meter
WWW=		https://www.nntb.no/~dreibh/netperfmeter/

LICENSE=	GPLv3+
LICENSE_FILE=	${WRKSRC}/COPYING

TEST_DEPENDS=	bash:shells/bash \
		getopt>=0:misc/getopt

USES=		cmake:testing compiler:c++20-lang pathfix shebangfix tar:xz

SHEBANG_FILES=	src/examples/plot-experiment src/netperfmeter-module-loader \
		src/pdfembedfonts src/plot-netperfmeter-results \
		src/plot-netperfmeter-results.R src/setpdfmetadata
SHEBANG_LANG=	Rscript

# Work-around for build issue on ARM:
# https://bugs.freebsd.org/285706 https://bugs.freebsd.org/292237
MAKE_ENV=	OMP_NUM_THREADS=1

PLIST_SUB=	DISTVERSION=${DISTVERSION}

OPTIONS_DEFINE=		NLS
OPTIONS_DEFAULT=	${OPTIONS_DEFINE} ${OPTIONS_MULTI_MODULES}
OPTIONS_MULTI=		MODULES
OPTIONS_MULTI_MODULES=	COMBINESUMMARIES CREATESUMMARY EXAMPLE_RESULTS \
			EXAMPLE_SCRIPTS EXTRACTVECTORS GETABSTIME \
			GETRELATIVEPATH ICONS LIBFILEIO NETPERFMETER \
			PDFEMBEDFONTS PLOT_PROGRAMS RUNTIMEESTIMATOR \
			SETPDFMETADATA
OPTIONS_SUB=		yes

COMBINESUMMARIES_DESC=	Build CombineSummaries tool
CREATESUMMARY_DESC=	Build CreateSummary tool
EXAMPLE_RESULTS_DESC=	Include example results
EXAMPLE_SCRIPTS_DESC=	Include example scripts
EXTRACTVECTORS_DESC=	Build ExtractVectors tool
GETABSTIME_DESC=	Build GetAbsTime tool
GETRELATIVEPATH_DESC=	Build GetRelativePath tool
ICONS_DESC=		Build NetPerfMeter icons and logo files
LIBFILEIO_DESC=		Build File I/O library (libfileio)
NETPERFMETER_DESC=	Build NetPerfMeter
PDFEMBEDFONTS_DESC=	Include PDFEmbedFonts tool
PLOT_PROGRAMS_DESC=	Include plot programs
RUNTIMEESTIMATOR_DESC=	Build RuntimeEstimator tool
SETPDFMETADATA_DESC=	Include SetPDFMetadata tool

COMBINESUMMARIES_IMPLIES=	LIBFILEIO
COMBINESUMMARIES_CMAKE_BOOL=	WITH_COMBINESUMMARIES

CREATESUMMARY_IMPLIES=		LIBFILEIO
CREATESUMMARY_CMAKE_BOOL=	WITH_CREATESUMMARY

EXAMPLE_RESULTS_CMAKE_BOOL=	WITH_EXAMPLE_RESULTS

EXAMPLE_SCRIPTS_RUN_DEPENDS=	bash:shells/bash \
				getopt>=0:misc/getopt \
				R-cran-data.table>0:devel/R-cran-data.table \
				R-cran-dplyr>0:math/R-cran-dplyr
EXAMPLE_SCRIPTS_CMAKE_BOOL=	WITH_EXAMPLE_SCRIPTS

EXTRACTVECTORS_IMPLIES=		LIBFILEIO
EXTRACTVECTORS_CMAKE_BOOL=	WITH_EXTRACTVECTORS

GETABSTIME_CMAKE_BOOL=	WITH_GETABSTIME

GETRELATIVEPATH_CMAKE_BOOL=	WITH_GETRELATIVEPATH

ICONS_BUILD_DEPENDS=	gm:graphics/GraphicsMagick \
			pdf2svg:graphics/pdf2svg
ICONS_USES=		ghostscript:build
ICONS_CMAKE_BOOL=	WITH_ICONS

LIBFILEIO_LIB_DEPENDS=	libzstd.so:archivers/zstd
LIBFILEIO_CMAKE_BOOL=	WITH_LIBFILEIO
LIBFILEIO_VARS=		USE_LDCONFIG=yes

NETPERFMETER_IMPLIES=		LIBFILEIO
NETPERFMETER_RUN_DEPENDS=	bash:shells/bash \
				getopt>=0:misc/getopt
NETPERFMETER_USES=		shared-mime-info
NETPERFMETER_CMAKE_BOOL=	WITH_NETPERFMETER

NLS_USES=	gettext-runtime gettext-tools
NLS_CMAKE_BOOL=	WITH_I18N

PDFEMBEDFONTS_RUN_DEPENDS=	bash:shells/bash \
				getopt>=0:misc/getopt \
				qpdf:print/qpdf
PDFEMBEDFONTS_USES=		ghostscript
PDFEMBEDFONTS_CMAKE_BOOL=	WITH_PDFEMBEDFONTS

PLOT_PROGRAMS_IMPLIES=		COMBINESUMMARIES PDFEMBEDFONTS SETPDFMETADATA
PLOT_PROGRAMS_RUN_DEPENDS=	bash:shells/bash \
				getopt>=0:misc/getopt \
				R-cran-data.table>0:devel/R-cran-data.table \
				R-cran-dplyr>0:math/R-cran-dplyr \
				R-cran-ggplot2>0:graphics/R-cran-ggplot2
PLOT_PROGRAMS_CMAKE_BOOL=	WITH_PLOT_PROGRAMS

RUNTIMEESTIMATOR_CMAKE_BOOL=	WITH_RUNTIMEESTIMATOR

SETPDFMETADATA_RUN_DEPENDS=	p5-Locale-gettext>=0:devel/p5-Locale-gettext \
				p5-PDF-API2>=0:textproc/p5-PDF-API2
SETPDFMETADATA_USES=		perl5
SETPDFMETADATA_USE=		PERL5=run
SETPDFMETADATA_CMAKE_BOOL=	WITH_SETPDFMETADATA

.include <bsd.port.mk>
