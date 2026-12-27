PORTNAME=	optparse
DISTVERSION=	1.9.1
CATEGORIES=	devel
DISTNAME=	${PORTNAME}_${DISTVERSION}

MAINTAINER=	longros@FreeBSD.org
COMMENT=	Command line flag parser inspired by Python\'s optparse
WWW=		https://cran.r-project.org/package=optparse

LICENSE=	GPLv2+
LICENSE_FILE=	${WRKSRC}/COPYING

CRAN_DEPENDS=	R-cran-getopt>=1.20.2:devel/R-cran-getopt
RUN_DEPENDS=	${CRAN_DEPENDS}
TEST_DEPENDS=	R-cran-testthat>0:devel/R-cran-testthat \
		R-cran-stringr>0:textproc/R-cran-stringr \
		R-cran-withr>0:devel/R-cran-withr

USES=		cran:auto-plist

.include <bsd.port.mk>
