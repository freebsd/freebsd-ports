PORTNAME=	octave-forge-raspi
PORTVERSION=	0.0.3
CATEGORIES=	math
MASTER_SITES=	SF/octave-raspberrypi/v${PORTVERSION}/
DISTNAME=	${OCTAVE_PKGNAME}-${DISTVERSIONFULL}

LICENSE=	GPLv3
LICENSE_FILE=	${WRKSRC}/COPYING

MAINTAINER=	stephen@FreeBSD.org
COMMENT=	Octave-forge package ${OCTAVE_PKGNAME}
WWW=		https://packages.octave.org/

RUN_DEPENDS+=	${OCTAVE_TARBALLS_DIR}/instrument-control.tar.gz:math/octave-forge-instrument-control

USES=		octave

OCTAVE_SRC=	${OCTAVE_DISTNAME}
WRKSRC=		${WRKDIR}/${OCTAVE_DISTNAME}

NO_ARCH=	yes
NO_BUILD=	yes

.include <bsd.port.mk>
