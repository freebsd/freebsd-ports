PORTNAME=	exiftags
PORTVERSION=	1.02
CATEGORIES=	graphics
MASTER_SITES=	https://johnst.org/sw/exiftags/

MAINTAINER=	multimedia@FreeBSD.org
COMMENT=	Exif tag utilities for JPEG, HEIC, and TIFF files
WWW=		https://johnst.org/sw/exiftags/ \
		https://github.com/ejohnst/exiftags

LICENSE=	BSD-4-Clause

USES=		cpe
CPE_VENDOR=	aertherwide
MAKE_ARGS=	CC="${CC}" CFLAGS="${CFLAGS}" PREFIX="${PREFIX}"

OPTIONS_DEFINE=	DOCS

do-install:
.for i in exifcom exiftags exiftime
	${INSTALL_PROGRAM} ${WRKSRC}/${i} ${STAGEDIR}${PREFIX}/bin
	${INSTALL_MAN} ${WRKSRC}/${i}.1 ${STAGEDIR}${PREFIX}/share/man/man1
.endfor
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
.for i in CHANGES README
	${INSTALL_DATA} ${WRKSRC}/${i} ${STAGEDIR}${DOCSDIR}
.endfor

.include <bsd.port.mk>
