PORTNAME=	janet-spork
DISTVERSIONPREFIX=	v
DISTVERSION=	1.2.0.20261113
CATEGORIES=	lang

MAINTAINER=	dave@freedave.net
COMMENT=	Janet Utilities (not quite stdlib)
WWW=		https://janet-lang.org/spork/index.html

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	janet>=1.38.0:lang/janet
RUN_DEPENDS=	janet>=1.38.0:lang/janet \
		git:devel/git

USE_GITHUB=	yes
GH_ACCOUNT=	janet-lang
GH_PROJECT=	spork
# This project doesn't get version updates often so I like to update periodically.
# But SHA don't sort correctly which is why you see a .YYYYMMDD above in DISTVERSION.
# Pick the date of the commit below.
GH_TAGNAME=	c55a6f2

MAKE_ENV=	JANET_PATH="../${_BDIR}"

# OK this works, and the file is much easier to deal with, keep eye out for:
# 	${WRKSRC}/${_BDIR}/bin/* ! *.h -> ${PREFIX}/bin/*
# 	${WRKSRC}/${_BDIR}/*.h -> ${PREFIX}/include/*.h
# 	${WRKSRC}/${_BDIR}/bundle/* -> ${PREFIX}/lib/janet/bundle/*
# 	${WRKSRC}/${_BDIR}/spork/* -> ${PREFIX}/lib/janet/spork/*
# 	${WRKSRC}/${_BDIR}/man/*.1 -> ${PREFIX}/share/man/man1/*.1.gz
#
# Notice the build system gzipped the man page too :)
SUB_FILES=	manifest.jdn
SUB_LIST=	GH_TAGNAME=${GH_TAGNAME} \
		DISTVERSION=${DISTVERSION}

_BDIR=jpm_tree

.include <bsd.port.pre.mk>

# This appears to be the only place we may need to alter prefix even though the
# default is usually correct.
post-patch:
	${REINPLACE_CMD} s,"/usr/local","${PREFIX}", ${WRKSRC}/spork/cc.janet

# remove un-necessary files here so they won't even be in pkg-plist
do-build:
	${MKDIR} ${WRKDIR}/${_BDIR}
	cd ${WRKSRC} && ${SETENV} ${MAKE_ENV} ${LOCALBASE}/bin/janet --install .
	${RM} ${WRKDIR}/${_BDIR}/spork/.keep-spork
	${RM} ${WRKDIR}/${_BDIR}/bundle/spork/init.janet
.for exe in janet-format janet-netrepl janet-pm
	${REINPLACE_CMD} s,"${WRKDIR}/${_BDIR}","${PREFIX}/lib/janet",g ${WRKDIR}/${_BDIR}/bin/${exe}
.endfor

do-install:
	cd ${WRKDIR}/${_BDIR} && ${COPYTREE_BIN} . ${STAGEDIR}${PREFIX}/include/janet "-name *\.h"
	cd ${WRKDIR}/${_BDIR}/bin && ${COPYTREE_BIN} . ${STAGEDIR}${PREFIX}/bin
	cd ${WRKDIR}/${_BDIR}/bundle && ${COPYTREE_SHARE} . ${STAGEDIR}${PREFIX}/lib/janet/bundle
	cd ${WRKDIR}/${_BDIR}/spork && ${COPYTREE_SHARE} . ${STAGEDIR}${PREFIX}/lib/janet/spork
	${INSTALL_MAN} ${WRKDIR}/${_BDIR}/man/man1/janet-pm.1 ${STAGEDIR}${PREFIX}/share/man/man1
	${INSTALL_DATA} ${WRKDIR}/manifest.jdn ${STAGEDIR}${PREFIX}/lib/janet/bundle/spork

do-test:
	cd ${WRKSRC} && ${SETENV} ${MAKE_ENV} ${LOCALBASE}/bin/janet -l ./bundle -e '(check)'

.include <bsd.port.post.mk>
