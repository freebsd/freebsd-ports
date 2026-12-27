PORTNAME=	odbc
DISTVERSION=	1.7.2
CATEGORIES=	databases
DISTNAME=	${PORTNAME}_${DISTVERSION}

MAINTAINER=	longros@FreeBSD.org
COMMENT=	Connect to ODBC compatible databases using the DBI interface
WWW=		https://odbc.r-dbi.org/

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

LIB_DEPENDS=	libodbc.so:databases/unixODBC
CRAN_DEPENDS=	R-cran-bit64>0:devel/R-cran-bit64 \
		R-cran-blob>=1.2.0:devel/R-cran-blob \
		R-cran-cli>0:devel/R-cran-cli \
		R-cran-DBI>=1.0.0:databases/R-cran-DBI \
		R-cran-hms>0:devel/R-cran-hms \
		R-cran-lifecycle>0:devel/R-cran-lifecycle \
		R-cran-Rcpp>=0.12.11:devel/R-cran-Rcpp \
		R-cran-rlang>=1.1.0:devel/R-cran-rlang \
		R-cran-vctrs>0:devel/R-cran-vctrs
RUN_DEPENDS=	${CRAN_DEPENDS}
TEST_DEPENDS=	R-cran-httr2>0:www/R-cran-httr2 \
		R-cran-magrittr>0:devel/R-cran-magrittr \
		R-cran-RSQLite>0:databases/R-cran-RSQLite \
		R-cran-testthat>=3.0.0:devel/R-cran-testthat \
		R-cran-tibble>0:devel/R-cran-tibble \
		R-cran-withr>0:devel/R-cran-withr

USES=		cran:auto-plist,compiles gmake

.include <bsd.port.mk>
