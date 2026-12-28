PORTNAME=	RcppEigen
DISTVERSION=	0.5.0.1-1
PORTREVISION=	1
CATEGORIES=	math
DISTNAME=	${PORTNAME}_${DISTVERSION}

MAINTAINER=	eduardo@FreeBSD.org
COMMENT=	Rcpp integration for the Eigen templated linear algebra library
WWW=		https://cran.r-project.org/package=RcppEigen

LICENSE=	GPLv2+
LICENSE_FILE=	${WRKSRC}/LICENSE

CRAN_DEPENDS=	R-cran-Rcpp>=0.11.0:devel/R-cran-Rcpp
RUN_DEPENDS=	${CRAN_DEPENDS}

USES=		cran:auto-plist,compiles

pre-install:
	@${RM} ${WRKSRC}/inst/include/Eigen/src/Core/arch/AltiVec/*.orig

.include <bsd.port.mk>
