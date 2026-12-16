PORTNAME=	brother-ql570
DISTVERSION=	${GIT_SRC_DATE}
PORTREVISION=	1
CATEGORIES=	print

MAINTAINER=	mr@freebsd.org
COMMENT=	Prints monochrome PNG files on the Brother QL-570 and QL-700
WWW=		https://github.com/sudomesh/ql570

LICENSE=        GPLv3
LICENSE_FILE=   ${WRKSRC}/LICENSE

LIB_DEPENDS=	libpng.so:graphics/png

USES=		pkgconfig

USE_GITHUB=	yes

GH_ACCOUNT=	sudomesh
GH_PROJECT=	ql570
GH_TAGNAME=	${GIT_SRC_HASH}

.include "Makefile.git_rev"

.include <bsd.port.pre.mk>

do-build:
		(cd ${WRKSRC} && ${SETENVI} ${CC} ${GH_PROJECT}.c -o ${GH_PROJECT} \
			${CFLAGS} `pkg-config --cflags libpng` ${CPPFLAGS} ${LDFLAGS} \
			`pkg-config --libs libpng`)

do-install:
		${INSTALL_PROGRAM} ${WRKSRC}/ql570 ${STAGEDIR}${PREFIX}/bin
		${MKDIR} ${STAGEDIR}${DATADIR}
		${INSTALL_MAN} ${WRKSRC}/README.md ${STAGEDIR}${DATADIR}/README.md
		${MKDIR} ${STAGEDIR}${EXAMPLESDIR}
		${INSTALL_DATA} ${WRKSRC}/examples/*.png ${STAGEDIR}${EXAMPLESDIR}

.include <bsd.port.post.mk>
