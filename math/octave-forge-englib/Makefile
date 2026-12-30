PORTNAME=	octave-forge-englib
DISTVERSION=	0.9.5
CATEGORIES=	math
MASTER_SITES=	https://github.com/englib-community/Englib/releases/download/v${DISTVERSION}/
DISTNAME=	englib-octave-${DISTVERSION}

MAINTAINER=	stephen@FreeBSD.org
COMMENT=	Octave-forge package ${OCTAVE_PKGNAME}
WWW=		https://packages.octave.org/

LICENSE=	APACHE20
LICENSE_FILE=	${WRKDIR}/${OCTAVE_SRC}/COPYING

USES=		octave

OCTAVE_SRC=	englib-octave-${DISTVERSION}

NO_BUILD=	yes
NO_ARCH=	yes

.include <bsd.port.mk>
