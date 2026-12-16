PORTNAME=	octave-forge-vrml
PORTVERSION=	1.0.14
CATEGORIES=	math
MASTER_SITES=	SF/octave/Octave%20Forge%20Packages/Individual%20Package%20Releases
DISTNAME=	${OCTAVE_PKGNAME}-${DISTVERSIONFULL}

LICENSE=	GPLv3
LICENSE_FILE=	${WRKSRC}/COPYING

MAINTAINER=	stephen@FreeBSD.org
COMMENT=	Octave-forge package ${OCTAVE_PKGNAME}
WWW=		https://packages.octave.org/

RUN_DEPENDS+=	${OCTAVE_TARBALLS_DIR}/statistics.tar.gz:math/octave-forge-statistics
RUN_DEPENDS+=	${OCTAVE_TARBALLS_DIR}/linear-algebra.tar.gz:math/octave-forge-linear-algebra
RUN_DEPENDS+=	${OCTAVE_TARBALLS_DIR}/miscellaneous.tar.gz:math/octave-forge-miscellaneous
RUN_DEPENDS+=	${OCTAVE_TARBALLS_DIR}/struct.tar.gz:math/octave-forge-struct

USES=		octave

OCTAVE_SRC=	${OCTAVE_PKGNAME}
WRKSRC=		${WRKDIR}/${OCTAVE_SRC}

NO_ARCH=	yes
NO_BUILD=	yes

.include <bsd.port.mk>
