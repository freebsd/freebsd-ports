PORTNAME=	tachyon
DISTVERSION=	0.98.9
PORTREVISION=	2
CATEGORIES=	graphics science
MASTER_SITES=	http://jedi.ks.uiuc.edu/~johns/raytracer/files/${DISTVERSION}/

MAINTAINER=	arrowd@FreeBSD.org
COMMENT=	Multiproccess ray tracing system
WWW=		http://jedi.ks.uiuc.edu/~johns/raytracer/

LICENSE=	BSD-3-Clause
LICENSE_FILE=	${WRKSRC}/Copyright

ALL_TARGET=	bsd
BUILD_WRKSRC=	${WRKSRC}/unix
WRKSRC=		${WRKDIR}/${PORTNAME}

PLIST_FILES=	bin/tachyon \
		lib/libtachyon.a

.include <bsd.port.pre.mk>

do-install:
	${INSTALL_PROGRAM} ${WRKSRC}/compile/bsd/tachyon ${STAGEDIR}${PREFIX}/bin
	${INSTALL_DATA} ${WRKSRC}/compile/bsd/libtachyon.a ${STAGEDIR}${PREFIX}/lib

.include <bsd.port.post.mk>
