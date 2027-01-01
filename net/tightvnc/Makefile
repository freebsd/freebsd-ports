PORTNAME=	tightvnc
PORTVERSION=	1.3.10
PORTREVISION=	12
CATEGORIES=	net java
MASTER_SITES=	SF/vnc-tight/TightVNC-unix/${PORTVERSION}
DISTNAME=	${PORTNAME}-${PORTVERSION}_unixsrc

PATCH_SITES=	ftp://ftp.dinoex.org/pub/tightvnc/
PATCHFILES=	tightvnc-patch-ansi3

MAINTAINER=	dinoex@FreeBSD.org
COMMENT=	Enhanced version of VNC
WWW=		https://www.tightvnc.com/

LICENSE=	GPLv2+
LICENSE_FILE=	${WRKSRC}/LICENCE.TXT

RUN_DEPENDS=	showrgb:x11/rgb \
		xauth:x11/xauth \
		xorg-fonts>=7.2:x11-fonts/xorg-fonts

USES=		cpe imake jpeg shebangfix perl5 tar:bzip2 xorg
USE_XORG=	ice sm x11 xaw xext xmu xt xpm

SHEBANG_FILES=	vncserver

MAKE_ARGS=	CC=${CC}
MAKE_JOBS_UNSAFE=	yes
ALL_TARGET=	World

CFLAGS+=	-fcommon # for build with clang-11, see https://sourceforge.net/p/vnc-tight/bugs/1523/
CFLAGS+=	-DEVENT_SWAP_PTR=1 -DEXTENSION_PROC_ARGS=void
CFLAGS+=	-Wno-return-type
CFLAGS+=	-Wno-int-conversion
CFLAGS+=	-Wno-pointer-sign -Wno-deprecated-non-prototype -Wno-variadic-macros
CFLAGS+=	-Wno-switch -Wno-format-extra-args -Wno-format-pedantic
CFLAGS+=	-Wno-knr-promoted-parameter

CONFLICTS=	tigervnc
WRKSRC=		${WRKDIR}/vnc_unixsrc
STRIP_BINDIR=

OPTIONS_DEFINE=	JVNC_VIEWER
OPTIONS_SUB=	yes
JVNC_VIEWER_DESC=	Install Java-based vnc viewer
JVNC_VIEWER_USES=	java

.ifdef(TIGHTVNC_BASE)
PREFIX=${TIGHTVNC_BASE}
.endif

.include <bsd.port.pre.mk>

.if ${ARCH} == aarch64
USE_GCC=	yes
.endif

.if exists(${PREFIX}/share/vnc/classes/index.vnc)
IGNORE=		vnc has already been installed, please uninstall it first
.endif

post-patch:
.for file in vncviewer/Imakefile Xvnc/config/cf/vnclibs.def
	${REINPLACE_CMD} -i '' -e "s|%%LOCALBASE%%|${LOCALBASE}|g" ${WRKSRC}/${file}
.endfor
	${REINPLACE_CMD} -i '' -e "s|/usr/local/share/tightvnc/classes|${DATADIR}/classes|g" \
		${WRKSRC}/vncserver
	${REINPLACE_CMD} -i '' -e "s|%%CC%%|${CC}|g ; \
		s|%%CFLAGS%%|${CFLAGS}|g" ${WRKSRC}/Xvnc/config/cf/FreeBSD.cf

do-install:
	(cd ${WRKSRC}; ./vncinstall ${STAGEDIR}${PREFIX}/bin ${STAGEDIR}${PREFIX}/share/man)
.if defined(STRIP) && ${STRIP} != ""
.for FILE in Xvnc vncviewer vncpasswd vncconnect
.if ${ARCH} == aarch64
	# workaround for gnu strip
	${STRIP_BINDIR}/usr/bin/strip ${STAGEDIR}${PREFIX}/bin/${FILE}
.else
	${STRIP_CMD} ${STAGEDIR}${PREFIX}/bin/${FILE}
.endif
.endfor
.endif

do-install-JVNC_VIEWER-on:
	@${MKDIR} ${STAGEDIR}${DATADIR}/classes
	${INSTALL_DATA} ${WRKSRC}/classes/*.* ${STAGEDIR}${DATADIR}/classes

.include <bsd.port.post.mk>
