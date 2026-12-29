PORTNAME=	tclX
DISTVERSIONPREFIX=	v
DISTVERSION=	9.0.0
CATEGORIES=	lang tcl devel

MAINTAINER=	ports@virtual-estates.net
COMMENT=	Extended Tcl
WWW=		https://github.com/flightaware/tclx

LICENSE=	TclTk
LICENSE_NAME=	Tcl/Tk License
LICENSE_FILE=	${WRKSRC}/license.terms
LICENSE_PERMS=	dist-mirror dist-sell pkg-mirror pkg-sell auto-accept

FLAVORS=	tcl8 tcl9 man
FLAVOR?=	${FLAVORS:[1]}
tcl8_PKGNAMEPREFIX=	tcl8-
tcl9_PKGNAMEPREFIX=	tcl9-
man_PKGNAMESUFFIX=	-man

.if ${FLAVOR} == man
COMMENT+=	(manual)
PLIST=		${.CURDIR}/pkg-plist.man
NO_ARCH=	yes
NO_BUILD=	yes
# The message is for those installing the extension itself
PKGMESSAGE=
.else
# The extension uses Tcl's stubs: no LIB_DEPENDS on libtcl* for it
USES=		autoreconf tcl:${FLAVOR:S/tcl8/86/:S/tcl9/91/},build,run,tea
CONFIGURE_ARGS=	--enable-shared \
		--includedir=${TCL_INCLUDEDIR} \
		--libdir=${PREFIX}/lib/tcl${TCL_VER}
ALL_TARGET=	binaries libraries
INSTALL_TARGET=	install-binaries install-libraries
TEST_ENV=	${MAKE_ENV} TCLLIBPATH=${WRKSRC} TCLX_LIBRARY=${WRKSRC}/library
PLIST_SUB=	TCL_VER=${TCL_VER} TCLX_VER=${DISTVERSION:R}
.endif

USE_GITHUB=	yes
GH_ACCOUNT=	flightaware
GH_PROJECT=	${PORTNAME:tl}

# Other names of the functions, which the manual pages describe
MANLINKS=	CmdWrite:TclCommandWriting \
		Handles:TclX_HandleAlloc Handles:TclX_HandleFree \
		Handles:TclX_HandleTblInit Handles:TclX_HandleTblRelease \
		Handles:TclX_HandleTblUseCount Handles:TclX_HandleWalk \
		Handles:TclX_HandleXlate \
		Keylist:TclX_KeyedListDelete Keylist:TclX_KeyedListGet \
		Keylist:TclX_KeyedListGetKeys Keylist:TclX_KeyedListSet \
		Keylist:TclX_NewKeyedListObj \
		TclXInit:Tclx_Init TclXInit:Tclxcmd_Init TclXInit:TclX_Main \
		TclXInit:Tkx_Init TclXInit:TkX_Main

.include <bsd.port.pre.mk>

.if ${FLAVOR} == man
do-install:
	${INSTALL_MAN} ${WRKSRC}/doc/TclX.n ${STAGEDIR}${PREFIX}/share/man/mann
	${INSTALL_MAN} ${WRKSRC}/doc/*.3 ${STAGEDIR}${PREFIX}/share/man/man3
.  for l in ${MANLINKS}
	${LN} -s ${l:C/:.*//}.3.gz \
	    ${STAGEDIR}${PREFIX}/share/man/man3/${l:C/.*://}.3.gz
.  endfor
.else
post-install:
	${STRIP_CMD} ${STAGEDIR}${PREFIX}/lib/tcl${TCL_VER}/tclx${DISTVERSION:R}/*.so

do-test:
	cd ${WRKSRC} && ${SETENV} ${TEST_ENV} ${TCLSH} tests/all.tcl
.endif

.include <bsd.port.post.mk>
