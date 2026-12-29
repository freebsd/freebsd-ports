PORTNAME=	tcllauncher
PORTVERSION=	1.10
DISTVERSIONPREFIX=	v
PORTREVISION=	2
CATEGORIES=	devel

MAINTAINER=	tcltk@FreeBSD.org
COMMENT=	Launcher program for Tcl applications
WWW=		https://github.com/flightaware/tcllauncher/

LICENSE=	MIT

RUN_DEPENDS=	tcl${TCL_VER:R}-tclX>0:lang/tclX@tcl${TCL_VER:R}

USES+=		tcl:tea autoreconf

USE_GITHUB=	yes
GH_ACCOUNT=	flightaware

GNU_CONFIGURE=	yes
GNU_CONFIGURE_MANPREFIX=	${PREFIX}/share

TCL_PKG=	Tcllauncher${PORTVERSION}

PLIST_FILES=	bin/${PORTNAME} \
		lib/${TCL_PKG}/tcllauncher.tcl \
		lib/${TCL_PKG}/tcllauncher-support.tcl \
		lib/${TCL_PKG}/pkgIndex.tcl \
		share/man/mann/${PORTNAME}.n.gz

.include <bsd.port.mk>
