PORTNAME=	duckplyr
DISTVERSION=	1.2.2
CATEGORIES=	math
DISTNAME=	${PORTNAME}_${DISTVERSION}

MAINTAINER=	longros@FreeBSD.org
COMMENT=	DuckDB-backed version of dplyr
WWW=		https://duckplyr.tidyverse.org/

LICENSE=	MIT

RUN_DEPENDS=	R-cran-cli>0:devel/R-cran-cli \
		R-cran-collections>0:math/R-cran-collections \
		R-cran-DBI>0:databases/R-cran-DBI \
		R-cran-dplyr>=1.2.0:math/R-cran-dplyr \
		R-cran-duckdb>=1.4.4:databases/R-cran-duckdb \
		R-cran-glue>0:devel/R-cran-glue \
		R-cran-jsonlite>0:converters/R-cran-jsonlite \
		R-cran-lifecycle>0:devel/R-cran-lifecycle \
		R-cran-magrittr>0:devel/R-cran-magrittr \
		R-cran-memoise>0:devel/R-cran-memoise \
		R-cran-pillar>=1.10.2:devel/R-cran-pillar \
		R-cran-rlang>=1.0.6:devel/R-cran-rlang \
		R-cran-tibble>0:devel/R-cran-tibble \
		R-cran-tidyselect>0:devel/R-cran-tidyselect \
		R-cran-vctrs>=0.6.3:devel/R-cran-vctrs
TEST_DEPENDS=	R-cran-dbplyr>0:databases/R-cran-dbplyr \
		R-cran-hms>0:devel/R-cran-hms \
		R-cran-lubridate>0:devel/R-cran-lubridate \
		R-cran-purrr>0:devel/R-cran-purrr \
		R-cran-readr>0:textproc/R-cran-readr \
		R-cran-testthat>=3.1.5:devel/R-cran-testthat \
		R-cran-usethis>0:devel/R-cran-usethis \
		R-cran-withr>0:devel/R-cran-withr

USES=		cran:auto-plist

.include <bsd.port.mk>
