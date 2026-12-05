PORTNAME=	ql570
DISTVERSION=	${GIT_SRC_DATE}
CATEGORIES=	print

MAINTAINER=	mr@freebsd.org
COMMENT=	Prints monochrome PNG files on the Brother QL-570 and QL-700
WWW=		https://github.com/sudomesh/ql570

LICENSE=        GPLv3
LICENSE_FILE=   ${WRKSRC}/LICENSE

LIB_DEPENDS=	libpng.so:graphics/png

USES=		gmake pkgconfig

USE_GITHUB=	yes

GH_ACCOUNT=	sudomesh
GH_TAGNAME=	${GIT_SRC_HASH}

.include "Makefile.git_rev"

.include <bsd.port.pre.mk>

post-patch:
		@${REINPLACE_CMD} -e 's|gcc|${CC}|' \
			${WRKSRC}/Makefile

do-install:
		${INSTALL_PROGRAM} ${WRKSRC}/ql570 ${STAGEDIR}${PREFIX}/bin
		${MKDIR} ${STAGEDIR}${DATADIR}
		${CP} -R ${WRKSRC}/README.md ${STAGEDIR}${DATADIR}/README.md
		${CP} -R ${WRKSRC}/examples ${STAGEDIR}${DATADIR}/examples

.include <bsd.port.post.mk>
