PORTNAME=	itcl4
DISTVERSION=	4.3.9
CATEGORIES=	lang
MASTER_SITES=	SF/tcl/Tcl/9.0.5
DISTNAME=	itcl${DISTVERSION}

MAINTAINER=	tcltk@FreeBSD.org
COMMENT=	Object-oriented extension to Tcl [incr Tcl]
WWW=		https://core.tcl.tk/itcl

LICENSE=	BSD3CLAUSE
LICENSE_FILE=	${WRKSRC}/license.terms

USES=		tcl:86+,tea

CONFIGURE_ARGS+=--includedir=${PREFIX}/include/itcl${DISTVERSION:R}
PLIST_SUB+=	PKGVER=${DISTVERSION} \
		SHORT_PKGVER=${DISTVERSION:R}
TEST_TARGET=	test

post-patch:
	${REINPLACE_CMD} -e '/TCLSH_ENV/s|TCL_LIBRARY=`.*`||' ${WRKSRC}/Makefile.in

post-install:
	${STRIP_CMD} ${STAGEDIR}${PREFIX}/lib/itcl${DISTVERSION}/lib${TCL_PKG_LIB_PREFIX}itcl${DISTVERSION}.so

.include <bsd.port.mk>
