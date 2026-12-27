PORTNAME=	Hmisc
DISTVERSION=	5.3-2
CATEGORIES=	devel
DISTNAME=	${PORTNAME}_${DISTVERSION}

MAINTAINER=	skreuzer@FreeBSD.org
COMMENT=	Harrell Miscellaneous functions useful for data analysis
WWW=		https://cran.r-project.org/package=Hmisc

LICENSE=	GPLv2 GPLv3
LICENSE_COMB=	dual

CRAN_DEPENDS=	R-cran-ggplot2>0:graphics/R-cran-ggplot2 \
		R-cran-gtable>0:math/R-cran-gtable \
		R-cran-gridExtra>0:graphics/R-cran-gridExtra \
		R-cran-data.table>0:devel/R-cran-data.table \
		R-cran-htmlTable>0:textproc/R-cran-htmlTable \
		R-cran-viridisLite>0:graphics/R-cran-viridisLite \
		R-cran-htmltools>0:textproc/R-cran-htmltools \
		R-cran-base64enc>0:converters/R-cran-base64enc \
		R-cran-colorspace>0:graphics/R-cran-colorspace \
		R-cran-rmarkdown>0:textproc/R-cran-rmarkdown \
		R-cran-knitr>0:print/R-cran-knitr \
		R-cran-Formula>0:math/R-cran-Formula
RUN_DEPENDS=	${CRAN_DEPENDS}

USES=		cran:auto-plist,compiles

.include <bsd.port.mk>
