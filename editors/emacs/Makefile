PORTNAME=	emacs
DISTVERSION=	31.1
PORTREVISION=	10
PORTEPOCH=	3
CATEGORIES=	editors
MASTER_SITES=	GNU

PATCH_SITES=	https://github.com/emacs-mirror/emacs/commit/
PATCHFILES=	205ae0b0583dbfe09e258164adbc49e130645221.patch?full_index=1:-p1 \
		5bf385dad6e5a2c2a9584252b99484cdbfeae66b.patch?full_index=1:-p1 \
		084d9a516f3709a2384902f51d9c580a1fa314e5.patch?full_index=1:-p1 \
		4d338b3cbc6bd4c842c3095addd02873373eac58.patch?full_index=1:-p1 \
		f1fee8291127b090046e3c2f3b442ecd15334ae8.patch?full_index=1:-p1 \
		25a99b0a22335e7b66263a0fb64f353e4dbb1b8e.patch?full_index=1:-p1

.if ${FLAVOR:U} == canna
PATCH_SITES+=	https://www.gentei.org/~yuuji/software/emacs31canna/:canna
PATCHFILES+=	emacs31.1canna-20260824.diff.gz:-p1:canna
.endif

MAINTAINER=	emacs@FreeBSD.org
COMMENT=	GNU editing macros ${COMMENT_${FLAVOR}}
WWW=		https://www.gnu.org/software/emacs/
COMMENT_nox=	(No X flavor)
COMMENT_canna=	(Canna Japanese input flavor)
COMMENT_wayland=	(Wayland flavor)

LICENSE=	GPLv3+
LICENSE_FILE=	${WRKSRC}/COPYING

LIB_DEPENDS=	libgmp.so:math/gmp

FLAVORS=			full canna nox wayland
canna_PKGNAMESUFFIX=		-canna
canna_LIB_DEPENDS=		libcanna.so:japanese/canna-lib
canna_CONFLICTS_INSTALL=	emacs emacs-nox emacs-wayland
canna_DESCR=			${.CURDIR}/pkg-descr-canna
full_CONFLICTS_INSTALL=		emacs-canna emacs-nox emacs-wayland
nox_PKGNAMESUFFIX=		-nox
nox_CONFLICTS_INSTALL=		emacs emacs-canna emacs-wayland
wayland_PKGNAMESUFFIX=		-wayland
wayland_CONFLICTS_INSTALL=	emacs emacs-canna emacs-nox

USES=		cpe gmake localbase:ldflags ncurses pkgconfig tar:xz
CPE_VENDOR=	gnu

GNU_CONFIGURE=		yes
CONFIGURE_ARGS=		--disable-build-details \
			--localstatedir=/var \
			--without-gconf \
			--without-libsystemd \
			--without-selinux
.if ${FLAVOR:U} == canna
CONFIGURE_ARGS+=	--with-canna
.elif ${FLAVOR:U} == nox
CONFIGURE_ARGS+=	--with-sound=no \
			--with-x-toolkit=no \
			--without-cairo \
			--without-dbus \
			--without-gconf \
			--without-gif \
			--without-gsettings \
			--without-imagemagick \
			--without-jpeg \
			--without-lcms2 \
			--without-libotf \
			--without-m17n-flt \
			--without-pgtk \
			--without-png \
			--without-rsvg \
			--without-tiff \
			--without-toolkit-scroll-bars \
			--without-webp \
			--without-x \
			--without-xim \
			--without-xpm \
			--without-xwidgets
.elif ${FLAVOR:U} == wayland
CONFIGURE_ARGS+=	--without-x
.else
CONFIGURE_ARGS+=	--with-x
.endif
# See r468320 to determine if/when the next line can be removed
CONFIGURE_ENV=		ac_cv_header_sys_sysinfo_h=no
# Patching .el files causes them to be native compiled at the bootstrap stage,
# which creates the native-lisp directory.  This in turn causes AOT to be
# silently skipped.  Only byte-compile them then, so the AOT pass native
# compiles everything later.
MAKE_ARGS+=		BYTE_COMPILE_EXTRA_FLAGS="--eval '(setq native-comp-bootstrap-deny-list (list \".\"))'"

CONFLICTS_INSTALL=	emacs-devel emacs-devel-nox

BINARY_ALIAS=	makeinfo=true
SUB_FILES=	default.el pkg-message site-start.el
SUB_LIST=	EMACS_VER=${DISTVERSION} \
		NATIVECOMP_COMMENT_END=${NATIVECOMP_COMMENT_END} \
		NATIVECOMP_COMMENT_START=${NATIVECOMP_COMMENT_START}

INFO=		auth autotype bovine calc ccmode cl dbus dired-x ebrowse ede \
		ediff edt efaq eglot eieio eintr elisp emacs emacs-gnutls \
		emacs-mime epa erc ert eshell eudc eww flymake forms gnus \
		htmlfontify idlwave ido info mairix-el message mh-e \
		modus-themes newsticker nxml-mode octave-mode org pcl-cvs pgg \
		rcirc reftex remember sasl sc semantic ses sieve smtpmail \
		speedbar srecode todo-mode tramp transient url use-package \
		vhdl-mode viper vtable widget wisent woman
INFO_PATH=	${DATADIR_REL}/info
.if ${FLAVOR:U} == canna
PLIST_FILES+=	${DATADIR}/${DISTVERSION}/lisp/canna.el.gz \
		${DATADIR}/${DISTVERSION}/lisp/canna.elc \
		${DATADIR}/${DISTVERSION}/lisp/isearch-ext.el.gz \
		${DATADIR}/${DISTVERSION}/lisp/isearch-ext.elc
.endif
PLIST_SUB=	EMACS_VER=${DISTVERSION} \
		GNU_HOST=${CONFIGURE_TARGET}

OPTIONS_DEFINE=			ACL DBUS GNUTLS GSETTINGS HARFBUZZ LCMS2 M17N \
				MAILUTILS MODULES NATIVECOMP OTF PGTK \
				SCROLLBARS SOURCES SQLITE3 THREADS TREESITTER \
				XFT XIM XML XWIDGETS
OPTIONS_GROUP=			GRAPHICS
OPTIONS_GROUP_GRAPHICS=		CAIRO GIF JPEG MAGICK PNG SVG TIFF WEBP XPM
OPTIONS_RADIO=			FILENOTIFY SOUND X11TOOLKIT
OPTIONS_RADIO_FILENOTIFY=	GFILE KQUEUE
OPTIONS_RADIO_SOUND=		ALSA OSS
OPTIONS_RADIO_X11TOOLKIT=	GTK2 GTK3 MOTIF XAW XAW3D

OPTIONS_DEFAULT=		ACL CAIRO DBUS GIF GNUTLS GSETTINGS GTK3 \
				HARFBUZZ JPEG KQUEUE LCMS2 MAILUTILS MODULES \
				OSS PNG SCROLLBARS SOURCES SQLITE3 SVG \
				THREADS TIFF TREESITTER WEBP XIM XML XPM

OPTIONS_EXCLUDE_armv7=		NATIVECOMP
OPTIONS_EXCLUDE_powerpc64=	NATIVECOMP

.if ${FLAVOR:U} == nox
OPTIONS_EXCLUDE=		ALSA CAIRO DBUS GFILE GIF GSETTINGS GTK2 GTK3 \
				HARFBUZZ JPEG LCMS2 M17N MAGICK MOTIF OSS OTF \
				PGTK PNG SCROLLBARS SVG TIFF WEBP XAW XAW3D XFT \
				XIM XPM XWIDGETS
.else
OPTIONS_DEFAULT+=		NATIVECOMP
.endif

.if ${FLAVOR:U} == wayland
OPTIONS_EXCLUDE+=		GTK2 MOTIF XAW XAW3D XIM ${PGTK_PREVENTS} \
				${PGTK_IMPLIES:@i@${${i}_PREVENTS}@}
OPTIONS_SLAVE+=			PGTK ${PGTK_IMPLIES} \
				${PGTK_IMPLIES:@i@${${i}_IMPLIES}@}
.endif

OPTIONS_SUB=			YES

ACL_DESC=		Access control list support
CAIRO_DESC=		Cairo graphics library support [implies PNG, prevents XFT]
FILENOTIFY_DESC=	File notification support
GFILE_DESC=		File notification via gfile
GRAPHICS_DESC=		Graphics support
GSETTINGS_DESC=		GSettings API for application settings
HARFBUZZ_DESC=		HarfBuzz for text shaping
KQUEUE_DESC=		File notification via kqueue
M17N_DESC=		M17N support for text-shaping [implies XFT]
MAGICK_DESC=		ImageMagick image processing support (deprecated)
MAILUTILS_DESC=		Mail framework via GNU Mailutils
MODULES_DESC=		Dynamic modules support
NATIVECOMP_DESC=	Emacs Lisp native compiler support
OTF_DESC=		Opentype fonts
PGTK_DESC=		Pure GTK GUI [implies CAIRO, GTK3]
SCROLLBARS_DESC=	Toolkit scroll-bars
SOURCES_DESC=		Install sources
SVG_DESC=		Scalable vector graphics support [implies PNG]
TREESITTER_DESC=	tree-sitter support
X11TOOLKIT_DESC=	X11 toolkit
XAW3D_DESC=		Athena3D widgets
XAW_DESC=		Athena widgets
XIM_DESC=		X Input Method
XWIDGETS_DESC=		Experimental GTK widgets [implies GTK3]

ACL_CONFIGURE_ENABLE=		acl
ALSA_LIB_DEPENDS=		libasound.so:audio/alsa-lib
ALSA_CONFIGURE_ON=		--with-sound=alsa
CAIRO_IMPLIES=			PNG
CAIRO_PREVENTS=			XFT
CAIRO_LIB_DEPENDS=		libfontconfig.so:x11-fonts/fontconfig \
				libfreetype.so:print/freetype2
CAIRO_USE=			GNOME=cairo
CAIRO_CONFIGURE_WITH=		cairo
DBUS_LIB_DEPENDS=		libdbus-1.so:devel/dbus
DBUS_CONFIGURE_WITH=		dbus
GFILE_USE=			GNOME=glib20
GFILE_CONFIGURE_ON=		--with-file-notification=gfile
GIF_LIB_DEPENDS=		libgif.so:graphics/giflib
GIF_CONFIGURE_WITH=		gif
GNUTLS_LIB_DEPENDS=		libgnutls.so:security/gnutls
GNUTLS_CONFIGURE_WITH=		gnutls
GSETTINGS_USE=			GNOME=glib20
GSETTINGS_CONFIGURE_WITH=	gsettings
GTK2_LIB_DEPENDS=		libfontconfig.so:x11-fonts/fontconfig \
				libfreetype.so:print/freetype2
GTK2_USE=			GNOME=cairo,gtk20
GTK2_CONFIGURE_ON=		--with-x-toolkit=gtk2
GTK3_LIB_DEPENDS=		libfontconfig.so:x11-fonts/fontconfig \
				libfreetype.so:print/freetype2
GTK3_USE=			GNOME=cairo,gtk30
GTK3_CONFIGURE_ON=		--with-x-toolkit=gtk3
HARFBUZZ_LIB_DEPENDS=		libharfbuzz.so:print/harfbuzz
HARFBUZZ_CONFIGURE_WITH=	harfbuzz
JPEG_USES=			jpeg
JPEG_CONFIGURE_WITH=		jpeg
KQUEUE_CONFIGURE_ON=		--with-file-notification=kqueue
LCMS2_LIB_DEPENDS=		liblcms2.so:graphics/lcms2
LCMS2_CONFIGURE_WITH=		lcms2
#LTO_CONFIGURE_ON=		--enable-link-time-optimization
M17N_IMPLIES=			XFT
M17N_LIB_DEPENDS=		libm17n.so:devel/m17n-lib
M17N_CONFIGURE_WITH=		m17n-flt
MAGICK_USES=			magick:7
MAGICK_CONFIGURE_WITH=		imagemagick
MAILUTILS_RUN_DEPENDS=		mailutils:mail/mailutils
MAILUTILS_CONFIGURE_WITH=	mailutils
MAILUTILS_CONFIGURE_ENV_OFF=	ac_cv_lib_lockfile_maillock=no \
				ac_cv_prog_liblockfile=no
MODULES_CONFIGURE_WITH=		modules
MOTIF_USES=			motif
MOTIF_CONFIGURE_ON=		--with-x-toolkit=motif
NATIVECOMP_USE=			GCC=13
NATIVECOMP_CONFIGURE_WITH=	native-compilation=aot
OSS_CONFIGURE_ON=		--with-sound=oss
OTF_LIB_DEPENDS=		libotf.so:print/libotf
OTF_CONFIGURE_WITH=		libotf
PGTK_IMPLIES=			CAIRO GTK3 SCROLLBARS
PGTK_PREVENTS=			M17N XFT XPM
PGTK_CATEGORIES=		wayland
PGTK_CONFIGURE_WITH=		pgtk
PNG_LIB_DEPENDS=		libpng16.so:graphics/png
PNG_CONFIGURE_WITH=		png
SCROLLBARS_CONFIGURE_WITH=	toolkit-scroll-bars
.if ${FLAVOR:U} == canna
SOURCES_PLIST_FILES=		${DATADIR}/${DISTVERSION}/src/canna.c
.endif
SQLITE3_USES=			sqlite:3
SQLITE3_CONFIGURE_WITH=		sqlite3
SVG_IMPLIES=			PNG
SVG_USE=			GNOME=cairo,librsvg2
SVG_CONFIGURE_WITH=		rsvg
THREADS_CONFIGURE_WITH=		threads
TIFF_LIB_DEPENDS=		libtiff.so:graphics/tiff
TIFF_CONFIGURE_WITH=		tiff
TREESITTER_IMPLIES=		MODULES
TREESITTER_LIB_DEPENDS=		libtree-sitter.so:devel/tree-sitter
TREESITTER_CONFIGURE_WITH=	tree-sitter
WEBP_LIB_DEPENDS=		libwebpdemux.so:graphics/webp
WEBP_CONFIGURE_WITH=		webp
XAW3D_LIB_DEPENDS=		libXaw3d.so:x11-toolkits/libXaw3d
XAW3D_CONFIGURE_ON=		--with-x-toolkit=athena
XAW_USE=			XORG=xaw
XAW_CONFIGURE_ON=		--with-x-toolkit=athena \
				--without-xaw3d
XFT_LIB_DEPENDS=		libfontconfig.so:x11-fonts/fontconfig \
				libfreetype.so:print/freetype2
XFT_USE=			XORG=xft,xrender
XFT_CONFIGURE_WITH=		xft
XIM_CONFIGURE_WITH=		xim
# keep XML_USES=gnome, because nox flavor does not have USES=gnome
XML_USES=			gnome
XML_USE=			GNOME=libxml2
XML_CONFIGURE_WITH=		xml2
XPM_USE=			XORG=xpm
XPM_CONFIGURE_WITH=		xpm
XWIDGETS_IMPLIES=		GTK3
XWIDGETS_LIB_DEPENDS=		libsoup-2.4.so:devel/libsoup \
				libwebkit2gtk-4.0.so:www/webkit2-gtk@40
XWIDGETS_USE=			XORG=xcomposite
XWIDGETS_CONFIGURE_WITH=	xwidgets

.include <bsd.port.options.mk>

.if ${PORT_OPTIONS:MNATIVECOMP}
NATIVECOMP_COMMENT_END=
NATIVECOMP_COMMENT_START=
.else
NATIVECOMP_COMMENT_END=		'*/'
NATIVECOMP_COMMENT_START=	'/*'
.endif

.if ${FLAVOR:U} != nox
USES+=		desktop-file-utils gnome
.if !${PORT_OPTIONS:MPGTK}
USES+=		xorg
USE_XORG+=	ice sm x11 xcb xcomposite xext xfixes xi xinerama xmu xrandr \
		xrender xt
.endif
.endif

.if !${PORT_OPTIONS:MGTK2} && !${PORT_OPTIONS:MGTK3} && !${PORT_OPTIONS:MMOTIF} && \
	!${PORT_OPTIONS:MXAW} && !${PORT_OPTIONS:MXAW3D}
CONFIGURE_ARGS+=	--with-x-toolkit=no
.endif

# Schema generation is dependent on both PGTK, and GSETTINGS options
# as per https://git.savannah.gnu.org/cgit/emacs.git/commit/?id=183936ee8e5
.if ${PORT_OPTIONS:MGSETTINGS} && ${PORT_OPTIONS:MPGTK}
GLIB_SCHEMAS+=	org.gnu.emacs.defaults.gschema.xml
.endif

.if ${FLAVOR} == nox
# With a desktop entry stage-qa will give a warning about requiring
# desktop-file-utils and portlint -C will give a warning about INSTALLS_ICONS,
# but don't pull in those dependencies with the nox flavor.
post-patch:
	@${REINPLACE_CMD} -e 's/^Terminal=.*$$/Terminal=true/' ${WRKSRC}/etc/emacs.desktop
.endif

post-install:
	@${RM} -r ${STAGEDIR}${PREFIX}/lib/systemd
	@(cd ${STAGEDIR}${PREFIX} && ${FIND} libexec/emacs/${DISTVERSION}/${CONFIGURE_TARGET}/ -name emacs-*.pdmp >> ${TMPPLIST})
	${INSTALL_DATA} ${WRKDIR}/default.el ${WRKDIR}/site-start.el ${STAGEDIR}${DATADIR}/site-lisp/

post-install-MAILUTILS-on:
	${LN} -sf ${PREFIX}/bin/movemail \
		${STAGEDIR}${PREFIX}/libexec/emacs/${DISTVERSION}/${CONFIGURE_TARGET}

# Natively compiled elisp files names include build checksum information, so add
# these files to the plist after the build.
post-install-NATIVECOMP-on:
	@(cd ${WRKSRC} && ${FIND} native-lisp -type f | ${SED} -e 's,^,lib/emacs/${DISTVERSION}/,') >> ${TMPPLIST}
	@${FIND} ${STAGEDIR}${PREFIX}/lib/emacs/${DISTVERSION}/native-lisp/ -name '*.eln*' -exec ${STRIP_CMD} {} +
	@${TEST} $$(${FIND} ${STAGEDIR}${PREFIX}/lib/emacs/${DISTVERSION}/native-lisp -name '*.eln' | wc -l) -ge 1500 || \
		(${ECHO_MSG} "===> AOT native compilation was skipped"; ${FALSE})
# site-start.el relies on these internals to load ports' elisp as native code; fail if they have disappeared
	@${WRKSRC}/src/emacs -Q --batch --eval "(unless (and \
		(boundp 'comp-eln-to-el-h) \
		(boundp 'comp-deferred-pending-h) \
		(fboundp 'native--compile-async)) (kill-emacs 1))" || \
		(${ECHO_MSG} "===> site-start.el: native compilation internals have changed"; ${FALSE})

post-install-SOURCES-on:
	@${MKDIR} ${STAGEDIR}${DATADIR}/${DISTVERSION}/src
	${INSTALL_DATA} ${WRKSRC}/src/*.[ch] ${STAGEDIR}${DATADIR}/${DISTVERSION}/src

.include <bsd.port.mk>
