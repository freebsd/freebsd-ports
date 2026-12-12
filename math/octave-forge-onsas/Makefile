PORTNAME=	octave-forge-onsas
DISTVERSIONPREFIX=	v
DISTVERSION=	0.2.5
CATEGORIES=	math

MAINTAINER=	stephen@FreeBSD.org
COMMENT=	Octave-forge package ${OCTAVE_PKGNAME}
WWW=		https://packages.octave.org/

LICENSE=	GPLv3
LICENSE_FILE=	${WRKSRC}/../COPYING

RUN_DEPENDS+=	${OCTAVE_TARBALLS_DIR}/instrument-control.tar.gz:math/octave-forge-instrument-control

#USES=		localbase octave pkgconfig autoreconf
USES=		octave
USE_GITHUB=	yes
GH_ACCOUNT=	ONSAS
GH_PROJECT=	ONSAS.m

OCTAVE_SRC=	ONSAS-${DISTVERSION}

NO_ARCH=	yes
NO_BUILD=	yes

.include <bsd.port.mk>
