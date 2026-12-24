PORTNAME=	RPostgres
DISTVERSION=	1.5.0
CATEGORIES=	databases
DISTNAME=	${PORTNAME}_${DISTVERSION}

MAINTAINER=	longros@FreeBSD.org
COMMENT=	C++ interface to PostgreSQL using cpp11
WWW=		https://cran.r-project.org/package=RPostgres

LICENSE=	MIT

CRAN_DEPENDS=	R-cran-bit64>0:devel/R-cran-bit64 \
		R-cran-blob>=1.2.0:devel/R-cran-blob \
		R-cran-cpp11>0:devel/R-cran-cpp11 \
		R-cran-DBI>=1.4.0:databases/R-cran-DBI \
		R-cran-hms>=1.0.0:devel/R-cran-hms \
		R-cran-lubridate>0:devel/R-cran-lubridate \
		R-cran-rlang>=1.0.0:devel/R-cran-rlang \
		R-cran-withr>0:devel/R-cran-withr
RUN_DEPENDS=	${CRAN_DEPENDS}
TEST_DEPENDS=	R-cran-testthat>=3.0.0:devel/R-cran-testthat

USES=		cran:auto-plist,compiles pgsql

.include <bsd.port.mk>
