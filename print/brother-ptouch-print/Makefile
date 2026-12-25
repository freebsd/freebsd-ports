PORTNAME=	brother-ptouch-print
DISTVERSION=	1.9
DISTVERSIONPREFIX=	v
PORTEPOCH=	1
PORTREVISION=	1

CATEGORIES=	print

MAINTAINER=	mr@freebsd.org
COMMENT=	Print labels on Brother P-Touch printers
WWW=		https://dominic.familie-radermacher.ch/projekte/ptouch-print/

LICENSE=        GPLv3
LICENSE_FILE=   ${WRKSRC}/COPYING

FETCH_DEPENDS=	git:devel/git
LIB_DEPENDS=	libargp.so:devel/argp-standalone \
		libgd.so:graphics/gd \
		libpng.so:graphics/png

USES=		cmake gettext-tools iconv jpeg pkgconfig tar:xz

do-fetch:
	@${MKDIR} ${_DISTDIR}
	cd ${_DISTDIR} && [ -f ${DISTNAME}.tar.xz ] || \
	( git clone https://git.familie-radermacher.ch/linux/ptouch-print.git ${DISTNAME} && \
        git --work-tree=${DISTNAME}  --git-dir=${DISTNAME}/.git checkout tags/${DISTVERSIONFULL} && \
	${TAR} -c --exclude .git -f - ${DISTNAME} | ${XZ_CMD} > ${DISTNAME}.tar.xz && \
	rm -rf ${DISTNAME} )

.include <bsd.port.mk>
