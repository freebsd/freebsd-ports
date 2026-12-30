PORTNAME=	WordNet
PORTVERSION=	3.0
PORTREVISION=	8
CATEGORIES=	textproc
MASTER_SITES=	http://wordnetcode.princeton.edu/${PORTVERSION}/:code
DISTFILES=	${DISTNAME}${EXTRACT_SUFX}:code

MAINTAINER=	ports@virtual-estates.net
WWW=		https://wordnet.princeton.edu/

LICENSE=	BSD3CLAUSE
LICENSE_FILE=	${WRKSRC}/LICENSE

FLAVORS=	common tcl8 tcl9
FLAVOR?=	${FLAVORS:[1]}
tcl8_PKGNAMEPREFIX=	tcl8-
tcl9_PKGNAMEPREFIX=	tcl9-

EXTRACT_ONLY=	${DISTFILES:M*code:S/:code//}
EXTRACT_AFTER_ARGS=--exclude dict

.if ${FLAVOR} == common
COMMENT=	Dictionaries and thesauri with a C library and browsers
MASTER_SITES+=	http://wordnetcode.princeton.edu/:dict
DISTFILES+=	wn3.1.dict.tar.gz:dict

USES=		tar:bzip2 uidfix
MAKE_ENV+=	STAGEDIR="${STAGEDIR}"
REINPLACE_ARGS=	-i ""
USE_LDCONFIG=	yes

CFLAGS+=	-Wno-parentheses
.else
COMMENT=	Tcl interface to WordNet
CATEGORIES+=	tcl

USES=		tar:bzip2 tcl:${FLAVOR:S/tcl8/86/:S/tcl9/91/}
MAKEFILE=	${FILESDIR}/tcl.mk
MAKE_ARGS=	SHLIB_NAME=${LIB_NAME} \
		TCL_INCLUDEDIR=${TCL_INCLUDEDIR} \
		TCL_LIB=tcl${TCL_SHLIB_VER} \
		WN_DATA=${DATADIR}

LIB_NAME=	libtclwn2.so.0
WN_DIR=		lib/tcl${TCL_VER}/Wordnet

SUB_FILES=	pkg-message
SUB_LIST=	TCL_VER=${TCL_VER}
PKGMESSAGE=	${WRKDIR}/pkg-message
PLIST=		${NONEXISTENT}
PLIST_FILES=	${WN_DIR}/${LIB_NAME} \
		${WN_DIR}/pkgIndex.tcl
.endif

.if ${FLAVOR} == common
post-patch:
	${REINPLACE_CMD} -e 's,/usr/local,${PREFIX},g' \
	    ${WRKSRC}/src/wnb ${WRKSRC}/doc/man/*.?
	${REINPLACE_CMD} -e 's,  *\\n,\\n,' ${WRKSRC}/include/wn.h

post-install:
	${MKDIR} ${STAGEDIR}${DATADIR}
	${INSTALL_DATA} ${WRKSRC}/lib/wnres/wn.xbm ${STAGEDIR}${DATADIR}
	${INSTALL_SCRIPT} ${WRKSRC}/src/wnb ${STAGEDIR}${PREFIX}/bin
	${TAR} -C ${STAGEDIR}${DATADIR} -x --no-same-owner	\
	    --strip-components 1	\
	    -f ${_DISTDIR}/${DISTFILES:M*dict:S/:dict//}	\
	    `${SED} -n -e '/\.xbm/d' -e 's,^%%DATADIR%%/,dict/,p' ${PLIST}`
.else
post-patch:
	${REINPLACE_CMD} -e 's,  *\\n,\\n,' ${WRKSRC}/include/wn.h

do-install:
	@${MKDIR} ${STAGEDIR}${PREFIX}/${WN_DIR}
	${INSTALL_LIB} ${WRKSRC}/${LIB_NAME} ${STAGEDIR}${PREFIX}/${WN_DIR}
	${ECHO_CMD} 'package ifneeded Wordnet ${PORTVERSION}' \
	    '[list load [file join $$dir ${LIB_NAME}] Wordnet]' \
	    > ${STAGEDIR}${PREFIX}/${WN_DIR}/pkgIndex.tcl
.endif

.include <bsd.port.mk>
