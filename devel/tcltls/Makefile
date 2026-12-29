PORTNAME=	tcltls
DISTVERSION=	2.0.1
CATEGORIES=	devel security tcl
MASTER_SITES=	https://core.tcl-lang.org/tcltls/uv/
DISTNAME=	${PORTNAME}${DISTVERSION}

MAINTAINER=	ports@virtual-estates.net
COMMENT=	Dynamically loadable SSL extensions for Tcl
WWW=		https://core.tcl-lang.org/tcltls

LICENSE=	TclTk
LICENSE_NAME=	Tcl/Tk License
LICENSE_FILE=	${WRKSRC}/license.terms
LICENSE_PERMS=	dist-mirror dist-sell pkg-mirror pkg-sell auto-accept

FLAVORS=	tcl${TCLTK_DEFAULT:R} ${tcl8 tcl9:L:Ntcl${TCLTK_DEFAULT:R}} man
FLAVOR?=	${FLAVORS:[1]}
PKGNAMEPREFIX=	${FLAVOR:Nman:C/.+/&-/}
man_PKGNAMESUFFIX=	-man

.if ${FLAVOR} == man
COMMENT+=	(manual)
NO_ARCH=	yes
NO_BUILD=	yes

PLIST_FILES=	share/man/mann/tls.n.gz
# The message is for those installing the extension itself
PKGMESSAGE=
.else
# The extension uses Tcl's stubs: no LIB_DEPENDS on libtcl* for it
USES=		ssl tcl:${FLAVOR:S/tcl8/86/:S/tcl9/91/},build,run,tea
PKG_DIR=	lib/tcl${TCL_VER}/${PORTNAME}${DISTVERSION}

CONFIGURE_ARGS=	--enable-ssl-fastpath \
		--libdir=${PREFIX}/lib/tcl${TCL_VER} \
		--with-openssl-includedir=${OPENSSLINC} \
		--with-openssl-libdir=${OPENSSLLIB}
ALL_TARGET=	binaries libraries
INSTALL_TARGET=	install-binaries
TEST_ENV=	${MAKE_ENV} ERROR_ON_FAILURES=1 PATH=${OPENSSLBASE}/bin:${PATH} \
		TCLLIBPATH=${WRKSRC}
# These need particular servers on the Internet
TEST_SKIP=	badssl.test browserleaks.test ssllabs.test

PLIST_FILES=	${PKG_DIR}/README.txt \
		${PKG_DIR}/lib${TCL_PKG_LIB_PREFIX}${TCL_PKG}.so \
		${PKG_DIR}/license.terms \
		${PKG_DIR}/pkgIndex.tcl \
		${PKG_DIR}/tls.tcl
.endif

.include <bsd.port.pre.mk>

.if ${FLAVOR} == man
do-install:
	${INSTALL_MAN} ${WRKSRC}/doc/tls.n ${STAGEDIR}${PREFIX}/share/man/mann
.else
post-install:
	${STRIP_CMD} ${STAGEDIR}${PREFIX}/${PKG_DIR}/*.so

# tlsIO.test looks for its server script in the current directory
do-test:
	cd ${WRKSRC}/tests && ${SETENV} ${TEST_ENV} ${TCLSH} all.tcl \
	    -notfile "${TEST_SKIP}"
.endif

.include <bsd.port.post.mk>
