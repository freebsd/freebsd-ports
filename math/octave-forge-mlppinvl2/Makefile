PORTNAME=	octave-forge-mlppinvl2
DISTVERSION=	1.1.2
CATEGORIES=	math
MASTER_SITES=	https://github.com/econcz/${OCTAVE_PKGNAME}/releases/download/v${DISTVERSION}/
DISTNAME=	${OCTAVE_PKGNAME}-${DISTVERSION}

MAINTAINER=	stephen@FreeBSD.org
COMMENT=	Octave-forge package ${OCTAVE_PKGNAME}
WWW=		https://packages.octave.org/

LICENSE=	MIT
LICENSE_FILE=	${WRKDIR}/${OCTAVE_SRC}/COPYING

RUN_DEPENDS+=	${OCTAVE_TARBALLS_DIR}/mclspl2.tar.gz:math/octave-forge-mclspl2

USES=		octave

OCTAVE_SRC=	${OCTAVE_PKGNAME}-${DISTVERSION}

NO_BUILD=	yes
NO_ARCH=	yes

.include <bsd.port.mk>
