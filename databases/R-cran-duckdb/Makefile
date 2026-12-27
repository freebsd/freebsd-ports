PORTNAME=	duckdb
DISTVERSION=	2.0.1
CATEGORIES=	databases
DISTNAME=	${PORTNAME}_${DISTVERSION}

MAINTAINER=	longros@FreeBSD.org
COMMENT=	DBI package for the DuckDB database management system
WWW=		https://r.duckdb.org/

LICENSE=	MIT

RUN_DEPENDS=	R-cran-DBI>0:databases/R-cran-DBI
TEST_DEPENDS=	R-cran-bit64>0:devel/R-cran-bit64 \
		R-cran-callr>0:devel/R-cran-callr \
		R-cran-clock>0:devel/R-cran-clock \
		R-cran-dbplyr>=2.6.0:databases/R-cran-dbplyr \
		R-cran-dplyr>0:math/R-cran-dplyr \
		R-cran-rlang>0:devel/R-cran-rlang \
		R-cran-sf>0:math/R-cran-sf \
		R-cran-testthat>=3.0.0:devel/R-cran-testthat \
		R-cran-tibble>0:devel/R-cran-tibble \
		R-cran-vctrs>0:devel/R-cran-vctrs \
		R-cran-withr>0:devel/R-cran-withr \
		R-cran-wk>0:math/R-cran-wk

USES=		cran:auto-plist,compiles

.include <bsd.port.mk>
