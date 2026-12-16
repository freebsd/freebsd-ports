PORTNAME=	uim
PORTVERSION=	2.0.1
PORTREVISION?=	0
CATEGORIES?=	textproc
.if !defined(UIM_SLAVE) && defined(WITHOUT_X11)
PKGNAMESUFFIX=	-nox11
.endif

MAINTAINER=	nobutaka@FreeBSD.org
COMMENT?=	Input method library
WWW=		https://github.com/uim/uim

LICENSE=	BSD3CLAUSE GPLv2+ GPLv3+ LGPL21+ PD
LICENSE_COMB=	multi
LICENSE_FILE=	${WRKSRC}/COPYING

BUILD_DEPENDS+=	autoconf-archive>0:devel/autoconf-archive

BROKEN_riscv64=		fails to configure: ./include/private/gcconfig.h:492:5: The collector has not been ported to this machine/OS combination

USES+=		autoreconf:build,2.69 desktop-file-utils gettext gmake gnome iconv libedit \
		libtool pathfix pkgconfig sqlite
USE_LDCONFIG=	yes
USE_GNOME+=	glib20 intltool

USE_GITHUB=	yes
GH_TUPLE=	uim:sigscheme:694e9b0:sigscheme \
		uim:libgcroots:d1f1183:libgcroots

GNU_CONFIGURE=	yes
GNU_CONFIGURE_MANPREFIX=${PREFIX}/share
CONFIGURE_ARGS+=	--enable-maintainer-mode \
			--with-sqlite3 --without-mozc

OPTIONS_DEFINE=	DOCS X11
OPTIONS_DEFAULT=	X11

.include <bsd.port.options.mk>

.if ${PORT_OPTIONS:MX11}
USES+=		xorg
USE_XORG+=	x11 xext
LIB_DEPENDS+=	libXft.so:x11-fonts/libXft
CONFIGURE_ARGS+=	--with-x --with-xft
.endif

.if !defined(UIM_SLAVE)
USES+=		perl5 ruby:build
USE_GNOME+=	librsvg2:build
USE_PERL5=	build
RUN_DEPENDS=	${LOCALBASE}/share/skk/SKK-JISYO.L:japanese/skk-jisyo
.if ${PORT_OPTIONS:MX11}
USE_GNOME+=	cairo gdkpixbuf gtk30
LIB_DEPENDS+=	libfreetype.so:print/freetype2 \
		libfontconfig.so:x11-fonts/fontconfig \
		libharfbuzz.so:print/harfbuzz
CONFIGURE_ARGS+=	--with-gtk3 --enable-default-toolkit=gtk3
.endif
CONFIGURE_ARGS+=	--enable-emacs --with-canna
.endif

CPPFLAGS+=	-I${LOCALBASE}/include
LDFLAGS+=	-L${LOCALBASE}/lib
CFLAGS+=	-I${LOCALBASE}/include

.if !defined(UIM_SLAVE)
DOCSDIR_JA=	${PREFIX}/share/doc/ja/uim
PLIST_SUB+=	DOCSDIR_JA="${DOCSDIR_JA:S,^${PREFIX}/,,}"
.endif

.if empty(PORT_OPTIONS:MX11)
PLIST_SUB+=	X11="@comment "
.else
PLIST_SUB+=	X11=""
.endif

.include <bsd.port.pre.mk>

.if ${ARCH} == "amd64"
CONFIGURE_ARGS+=	--enable-storage=fatty
.endif

.for _x in x xft gtk3 gtk4 qt5 qt6 anthy anthy-utf8 canna m17nlib rime scim dict ibus wayland wineime
.if ${CONFIGURE_ARGS:M--with-${_x}} == ""
CONFIGURE_ARGS+=--without-${_x}
.endif
.endfor
.for _x in gnome3-applet kde5-applet emacs pref
.if ${CONFIGURE_ARGS:M--enable-${_x}} == ""
CONFIGURE_ARGS+=--disable-${_x}
.endif
.endfor

post-extract:
	${CP} -R ${WRKSRC_sigscheme}/* ${WRKSRC}/subprojects/sigscheme
	${MKDIR} ${WRKSRC}/subprojects/sigscheme/subprojects/libgcroots
	${CP} -R ${WRKSRC_libgcroots}/* ${WRKSRC}/subprojects/sigscheme/subprojects/libgcroots

post-patch:
.for f in predict-custom.scm predict-look-skk.scm
	${REINPLACE_CMD} -e 's|%PREFIX%|${PREFIX}|g' ${WRKSRC}/scm/${f}
.endfor

pre-configure:
	cd ${WRKSRC} && ${SETENV} ${CONFIGURE_ENV} ./autogen.sh

do-build:
.if !defined(UIM_SLAVE)
.for d in replace subprojects/sigscheme uim scm xim po fep emacs pixmaps byeoru-data data
	cd ${WRKSRC}/${d} && ${MAKE_CMD}
.endfor
.if ${PORT_OPTIONS:MX11}
	cd ${WRKSRC}/gtk3/candwin && ${MAKE_CMD}
.endif
.endif

do-install:
.if !defined(UIM_SLAVE)
	cd ${WRKSRC} && ${MAKE_CMD} DESTDIR=${STAGEDIR} install-data-am
.for d in subprojects/sigscheme uim scm xim fep emacs pixmaps byeoru-data data
	cd ${WRKSRC}/${d} && ${MAKE_CMD} DESTDIR=${STAGEDIR} install-strip
.endfor
.if ${PORT_OPTIONS:MDOCS}
	${MKDIR} ${STAGEDIR}${DATADIR}/helperdata
	${MKDIR} ${STAGEDIR}${DOCSDIR}
	cd ${WRKSRC}/doc && for f in `${MAKE} -V EXTRA_DIST` ; do \
		${INSTALL_DATA} $${f} ${STAGEDIR}${DOCSDIR}/$${f} ; \
	done
	${MKDIR} ${STAGEDIR}${DOCSDIR_JA}
	cd ${WRKSRC}/doc && for f in `${MAKE} -V EXTRA_DIST_JA` ; do \
		${INSTALL_DATA} $${f} ${STAGEDIR}${DOCSDIR_JA}/$${f} ; \
	done
	${MKDIR} ${STAGEDIR}${DOCSDIR_JA}/fep
	${INSTALL_DATA} ${WRKSRC}/fep/README.ja ${STAGEDIR}${DOCSDIR_JA}/fep/README.ja
.endif
	cd ${WRKSRC}/po && ${MAKE_CMD} DESTDIR=${STAGEDIR} install
.if ${PORT_OPTIONS:MX11}
	cd ${WRKSRC}/gtk3/candwin && ${MAKE_CMD} DESTDIR=${STAGEDIR} install-strip
.endif
.endif

.include <bsd.port.post.mk>
