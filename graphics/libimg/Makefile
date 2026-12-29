PORTNAME=	libimg
DISTVERSION=	2.2.0
CATEGORIES=	graphics tk tcl
MASTER_SITES=	SF/tkimg/tkimg/${DISTVERSION:R}/tkimg%20${DISTVERSION}
DISTNAME=	Img-${DISTVERSION}

MAINTAINER=	ports@virtual-estates.net
COMMENT=	Image format handlers for Tk
WWW=		https://sourceforge.net/projects/tkimg/

LICENSE=	TclTk
LICENSE_NAME=	Tcl/Tk License
LICENSE_FILE=	${WRKSRC}/license.terms
LICENSE_PERMS=	auto-accept pkg-sell pkg-mirror dist-sell dist-mirror

FLAVORS=	tcl8 tcl9 man
FLAVOR?=	${FLAVORS:[1]}
tcl8_PKGNAMEPREFIX=	tcl8-
tcl9_PKGNAMEPREFIX=	tcl9-
man_PKGNAMESUFFIX=	-man

USES=		dos2unix
DOS2UNIX_GLOB=	*.[ch] *.in *.inc *.man *.msg *.tcl *.test RunTests \
		configure license.terms
# We don't need the bundled libraries, nor the wrappers around them:
EXTRACT_AFTER_ARGS=	--exclude ${DISTNAME}/compat \
		--exclude ${DISTNAME}/libjpeg \
		--exclude ${DISTNAME}/libpng \
		--exclude ${DISTNAME}/libtiff \
		--exclude ${DISTNAME}/zlib \
		--exclude win

.if ${FLAVOR} == man
COMMENT+=	(manual and examples)
BUILD_DEPENDS=	dtplite:devel/tcllib
NO_ARCH=	yes
PLIST=		${.CURDIR}/pkg-plist.man
PORTEXAMPLES=	*
OPTIONS_DEFINE=	EXAMPLES
# The message is for those installing the extension itself
PKGMESSAGE=
.else
LIB_DEPENDS=	libpng.so:graphics/png \
		libtiff.so:graphics/tiff

# The extension uses Tcl's and Tk's stubs: no LIB_DEPENDS on libtk* for it
USES+=		display:test jpeg tk:${FLAVOR:S/tcl8/86/:S/tcl9/91/},build,run,tea xorg
USE_XORG=	x11
CONFIGURE_ARGS=	--enable-shared \
		--includedir=${TK_INCLUDEDIR} \
		--libdir=${PREFIX}/lib/tcl${TCL_VER}
INSTALL_TARGET=	install-libraries
# Tk's own libraries are listed in TK_LIBS, whether or not we use them
LDFLAGS+=	-Wl,--as-needed
MAKE_ARGS=	INSTALL_ROOT="${STAGEDIR}"
TEST_ENV+=	TCLLIBPATH="${WRKSRC}"
PLIST_SUB=	TCL_VER=${TCL_VER} VER=${DISTVERSION}
.endif

# Directories with the bundled libraries, their nicknames and linker flags
SYSLIBS=	libjpeg jpeg -ljpeg \
		libpng png -lpng \
		libtiff tiff -ltiff \
		zlib zlib -lz

.include <bsd.port.pre.mk>

.if ${FLAVOR} == man
do-build:
	${MKDIR} ${WRKDIR}/man
	cd ${WRKSRC}/doc && for m in *.man; do \
	    dtplite -ext n -o ${WRKDIR}/man nroff $$m || exit 1; done

do-install:
	${INSTALL_MAN} ${WRKDIR}/man/*.n ${STAGEDIR}${PREFIX}/share/man/mann

do-install-EXAMPLES-on:
	${MKDIR} ${STAGEDIR}${EXAMPLESDIR}/msgs
	${INSTALL_SCRIPT} ${WRKSRC}/tests/demo/*.tcl ${STAGEDIR}${EXAMPLESDIR}
	${INSTALL_DATA} ${WRKSRC}/tests/demo/msgs/*.msg \
	    ${STAGEDIR}${EXAMPLESDIR}/msgs
.else
# Make the image handlers use the system libraries instead of the bundled ones
post-patch:
.  for d l f in ${SYSLIBS}
	${MKDIR} ${WRKSRC}/$d
	${CP} ${FILESDIR}/$ltcl.h ${WRKSRC}/$d/
	${PRINTF} "$ltcl_%s\n" "VERSION=system" "SRC_DIR=${WRKSRC}/$d" \
	    "BUILD_STUB_LIB_PATH=${WRKSRC}/$d/none" \
	    "STUB_LIB_SPEC='-L${LOCALBASE}/lib $f'" \
	    > ${WRKSRC}/$d/$ltclConfig.sh
.  endfor

post-configure:
	${REINPLACE_CMD} -e '/^SUBDIRS/s/ zlib libpng libtiff libjpeg / /' \
	    ${WRKSRC}/Makefile

post-install:
	${STRIP_CMD} ${STAGEDIR}${PREFIX}/lib/tcl${TCL_VER}/Img${DISTVERSION}/*.so

# The last two scripts do not report failures through their exit codes.
do-test:
	cd ${WRKSRC}/tests && \
	    ${SETENV} ${TEST_ENV} ${TCLSH} all.tcl
	cd ${WRKSRC}/tests/visualtests && \
	    ${SETENV} ${TEST_ENV} ${TCLSH} RunTests --auto | \
	    ${AWK} '/ failed: / {bad = 1} {print} END {exit bad}'
	cd ${WRKSRC}/tests/dpitests && \
	    ${SETENV} ${TEST_ENV} ${TCLSH} DpiReadWrite.tcl | \
	    ${AWK} '/^Error/ {bad = 1} {print} END {exit bad}'
.endif

.include <bsd.port.post.mk>
