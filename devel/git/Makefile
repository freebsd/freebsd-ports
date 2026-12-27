PORTNAME=	git
DISTVERSION=	2.98.0
CATEGORIES=	devel
MASTER_SITES=	KERNEL_ORG/software/scm/git
DISTFILES=	${DISTNAME}${EXTRACT_SUFX} \
		${PORTNAME}-manpages-${DISTVERSION}${EXTRACT_SUFX}
# We manually extract the htmldocs.
EXTRACT_ONLY=	${DISTNAME}${EXTRACT_SUFX} \
		${PORTNAME}-manpages-${DISTVERSION}${EXTRACT_SUFX}

MAINTAINER=	garga@FreeBSD.org
COMMENT?=	Distributed source code management tool ${COMMENT_${FLAVOR}}
WWW=		https://git-scm.com/

LICENSE=	GPLv2
LICENSE_FILE=	${WRKSRC}/COPYING

SUBPORT?=	core

.if ${SUBPORT} != core
PKGNAMESUFFIX=	-${SUBPORT}
.endif

.if ${SUBPORT} == core
FLAVORS=			default lite tiny
default_CONFLICTS_INSTALL=	git-lite git-tiny
lite_CONFLICTS_INSTALL=		git git-tiny
lite_DESCR=			${.CURDIR}/pkg-descr-lite
lite_PKGNAMESUFFIX=		-lite
tiny_CONFLICTS_INSTALL=		git git-lite
tiny_DESCR=			${.CURDIR}/pkg-descr-tiny
tiny_PKGNAMESUFFIX=		-tiny
.endif

USES=		autoreconf cpe gmake localbase:ldflags shebangfix tar:xz
CPE_VENDOR=	git-scm

.if ${SUBPORT} == core
USES+=		ssl
COMMENT_lite=	(lite flavor)
COMMENT_tiny=	(tiny flavor)

USE_RC_SUBR=	git_daemon
.endif

SHEBANG_FILES=	contrib/*/*.perl contrib/*/*.pl contrib/*/*/*.perl \
		contrib/*/*/*.pl contrib/contacts/git-contacts \
		contrib/fast-import/import-zips.py \
		templates/hooks/fsmonitor-watchman.sample

GNU_CONFIGURE=	yes
# Do not pick up libcharset.h from converters/libiconv in LOCALBASE
CONFIGURE_ARGS=	ac_cv_header_libcharset_h=no

MAKE_ENV=	V=1

TEST_TARGET=	test

.if ${SUBPORT} == core

MAKE_ARGS=	DEVELOPER= \
		gitwebdir=${EXAMPLESDIR}/gitweb \
		htmldir=${DOCSDIR} \
		INSTALL_STRIP=${STRIP} \
		NO_RUST=yes \
		NO_TCLTK=yes \
		OPENSSL_SHA256=YesPlease \
		OPENSSLDIR=${OPENSSLBASE}

SUB_FILES=	gitweb.conf pkg-message

USERS=		git_daemon
GROUPS=		git_daemon

OPTIONS_DEFINE=		CONTRIB CURL DOCS GITWEB ICONV LIBSECRET NLS PCRE2 PERL \
			SEND_EMAIL SUBTREE ZLIBNG
OPTIONS_DEFAULT=	CONTRIB CURL GITWEB ICONV PCRE2 PERL SEND_EMAIL SUBTREE

. if ${FLAVOR:U} == lite
OPTIONS_EXCLUDE+=	CONTRIB GITWEB PERL
. elif ${FLAVOR:U} == tiny
OPTIONS_EXCLUDE:=	${OPTIONS_DEFINE:NCURL}
OPTIONS_SLAVE=		CURL
. endif

. if !empty(FLAVOR) && ${FLAVOR:U} != default
OPTIONS_FILE=	${PORT_DBDIR}/${OPTIONS_NAME}/${FLAVOR}-options
. endif

OPTIONS_SUB=	yes

CONTRIB_DESC=		Install contributed scripts
CURL_DESC=		Install curl support (provides HTTPS transport)
GITWEB_DESC=		Install gitweb
LIBSECRET_DESC=		Build libsecret credential helper
PCRE2_DESC=		Use Perl Compatible Regular Expressions (v2)
SEND_EMAIL_DESC=	Enable the git-send-email(1) script
SUBTREE_DESC=		Install git-subtree
ZLIBNG_DESC=		Use zlib-ng instead of zlib

CURL_LIB_DEPENDS=	libcurl.so:ftp/curl \
			libexpat.so:textproc/expat2
CURL_MAKE_ARGS_OFF=	NO_CURL=1 \
			NO_EXPAT=1
CURL_MAKE_ENV=		CURLDIR=${LOCALBASE}

DOCS_DISTFILES=	${PORTNAME}-htmldocs-${DISTVERSION}${EXTRACT_SUFX}

GITWEB_IMPLIES=		PERL
GITWEB_RUN_DEPENDS=	p5-CGI>=0:www/p5-CGI
GITWEB_MAKE_ARGS_OFF=	NO_GITWEB=1

ICONV_USES=		iconv
ICONV_MAKE_ARGS_OFF=	NO_ICONV=1

LIBSECRET_LIB_DEPENDS=	libsecret-1.so:security/libsecret
LIBSECRET_USES=		gnome pkgconfig
LIBSECRET_USE=		GNOME=glib20

NLS_USES=		gettext
NLS_MAKE_ARGS_OFF=	NO_GETTEXT=yes

PCRE2_LIB_DEPENDS=	libpcre2-8.so:devel/pcre2
PCRE2_CONFIGURE_WITH=	libpcre

PERL_BUILD_DEPENDS=	p5-Error>=0:lang/p5-Error
PERL_RUN_DEPENDS=	p5-Error>=0:lang/p5-Error
PERL_USES=		perl5
PERL_CONFIGURE_WITH=	perl=${PERL}
PERL_MAKE_ARGS=		NO_PERL_CPAN_FALLBACKS=YesPlease \
			perllibdir=${SITE_PERL}
PERL_MAKE_ARGS_OFF=	NO_PERL=1

SEND_EMAIL_IMPLIES=	PERL
SEND_EMAIL_RUN_DEPENDS=	p5-Authen-SASL>=0:security/p5-Authen-SASL \
			p5-IO-Socket-SSL>=0:security/p5-IO-Socket-SSL \
			p5-Mail-Tools>=0:mail/p5-Mail-Tools

SUBTREE_BUILD_DEPENDS=	asciidoctor:textproc/rubygem-asciidoctor \
			xmlto:textproc/xmlto

ZLIBNG_LIB_DEPENDS=	libz-ng.so:archivers/zlib-ng
ZLIBNG_MAKE_ARGS=	ZLIB_NG=YesPlease \
			ZLIB_NG_PATH=${LOCALBASE}

.else

NO_ARCH=	yes
MAKE_ARGS=	NO_GETTEXT=yes \
		NO_RUST=yes \
		NO_TCLTK=yes

RUN_DEPENDS+=	git=${PKGVERSION}:devel/git

. if ${SUBPORT} == cvs
USES+=			perl5
USE_PERL5=		run
CONFIGURE_ARGS+=	--with-perl=${PERL}
MAKE_ARGS+=		perllibdir=${SITE_PERL}
ALL_TARGET=		git-cvsexportcommit git-cvsimport git-cvsserver
RUN_DEPENDS+=		cvsps:devel/cvsps \
			p5-DBD-SQLite>=0:databases/p5-DBD-SQLite
. elif ${SUBPORT} == gui
USES+=			tk
MAKE_ARGS+=		gitexecdir=${PREFIX}/libexec/git-core \
			prefix=${PREFIX} \
			TCL_PATH=${TCLSH} \
			TCLTK_PATH=${WISH}
. elif ${SUBPORT} == p4
ALL_TARGET=		git-p4
. elif ${SUBPORT} == svn
USES+=			perl5
USE_PERL5=		run
CONFIGURE_ARGS+=	--with-perl=${PERL}
MAKE_ARGS+=		perllibdir=${SITE_PERL}
ALL_TARGET=		git-svn
RUN_DEPENDS+=		p5-Term-ReadKey>=0:devel/p5-Term-ReadKey
.  if ${WITH_SUBVERSION_VER:U} == LTS
RUN_DEPENDS+=		p5-subversion-lts>=0:devel/p5-subversion
.  else
RUN_DEPENDS+=		p5-subversion>=0:devel/p5-subversion
.  endif
. endif
.endif

.include <bsd.port.options.mk>

.if ${SUBPORT} == p4 || ${PORT_OPTIONS:MCONTRIB}
USES+=			python
CONFIGURE_ARGS+=	--with-python=${PYTHON_CMD}
.else
CONFIGURE_ARGS+=	--without-python
.endif

.if ${SUBPORT} != gui
RMMAN1+=	git-citool.1 git-gui.1 gitk.1
.endif

.if ${SUBPORT} != p4
RMMAN1+=	git-p4.1
.endif

.if ${SUBPORT} != svn
RMMAN1+=	git-svn.1
.endif

.if ${SUBPORT} != cvs
RMMAN1+=	git-cvsimport.1 git-cvsexportcommit.1 git-cvsserver.1
RMMAN7+=	gitcvs-migration.7
.endif

.if ${SUBPORT} == core && !${PORT_OPTIONS:MSEND_EMAIL}
RMMAN1+=	git-send-email.1
.endif

post-extract-DOCS-on:
	@${MKDIR} ${WRKDIR}/htmldocs
	@cd ${WRKDIR}/htmldocs && ${EXTRACT_CMD} ${EXTRACT_BEFORE_ARGS} \
		${DISTDIR}/${PORTNAME}-htmldocs-${DISTVERSION}${EXTRACT_SUFX} \
		${EXTRACT_AFTER_ARGS}

post-patch:
.for FILE in ${RMMAN1}
	@${RM} ${WRKDIR}/man1/${FILE}
.endfor
.for FILE in ${RMMAN7}
	@${RM} ${WRKDIR}/man7/${FILE}
.endfor
.if ${SUBPORT} != cvs
	@${REINPLACE_CMD} -e '/git-cvsexportcommit.perl/d; \
		/git-cvsimport.perl/d; \
		/git-cvsserver.perl/d; \
		s/git-cvsserver//' \
		${WRKSRC}/Makefile
.endif
.if ${SUBPORT} != p4
	@${REINPLACE_CMD} -e '/^SCRIPT_PYTHON += git-p4.py$$/d' \
		${WRKSRC}/Makefile
.endif
.if ${SUBPORT} != svn
	@${REINPLACE_CMD} -e '/git-svn.perl/d' ${WRKSRC}/Makefile
.endif

post-patch-GITWEB-on:
	@${REINPLACE_CMD} -e "s,/usr/bin/perl,${PERL}," \
		${WRKSRC}/t/lib-gitweb.sh

.if ${SUBPORT} == core
post-build-CONTRIB-on:
	${SETENVI} ${WRK_ENV} ${MAKE_ENV} ${MAKE_CMD} \
		-C ${WRKSRC}/contrib/diff-highlight \
		PERL_PATH=${LOCALBASE}/bin/perl
	${RM} ${WRKSRC}/contrib/diff-highlight/shebang.perl

post-build-LIBSECRET-on:
	${SETENVI} ${WRK_ENV} ${MAKE_ENV} ${MAKE_CMD} \
		-C ${WRKSRC}/contrib/credential/libsecret

post-install:
	(cd ${WRKDIR}/man1/ && \
		${COPYTREE_SHARE} . ${STAGEDIR}${PREFIX}/share/man/man1)
	(cd ${WRKDIR}/man5/ && \
		${COPYTREE_SHARE} . ${STAGEDIR}${PREFIX}/share/man/man5)
	(cd ${WRKDIR}/man7/ && \
		${COPYTREE_SHARE} . ${STAGEDIR}${PREFIX}/share/man/man7)
	@${MKDIR} ${STAGEDIR}${PREFIX}/etc/bash_completion.d
	${INSTALL_SCRIPT} ${WRKSRC}/contrib/completion/git-completion.bash \
		${STAGEDIR}${PREFIX}/etc/bash_completion.d/

post-install-DOCS-on:
# Manually remove the index.html symlink before installing, and then
# recreate it after. This is necessary because the distfile is
# extracted with --no-same-owner. If the distfile is extracted as a
# non-root user then the symlink will have the incorrect owner.
	${RM} ${WRKDIR}/htmldocs/index.html
	${MKDIR} ${STAGEDIR}${DOCSDIR}
	(cd ${WRKDIR}/htmldocs/ && ${COPYTREE_SHARE} . ${STAGEDIR}${DOCSDIR})
	${LN} -s git.html ${STAGEDIR}${DOCSDIR}/index.html

post-install-SEND_EMAIL-off:
	${RM} ${STAGEDIR}${PREFIX}/libexec/git-core/git-send-email

post-install-SUBTREE-on:
	cd ${WRKSRC}/Documentation && ${SETENVI} ${WRK_ENV} ${MAKE_ENV} \
		${MAKE_CMD} ${MAKE_FLAGS} Makefile USE_ASCIIDOCTOR=1 \
		${MAKE_ARGS} asciidoctor-extensions.rb
	cd ${WRKSRC}/contrib/subtree && ${SETENVI} ${WRK_ENV} ${MAKE_ENV} \
		${MAKE_CMD} ${MAKE_FLAGS} Makefile USE_ASCIIDOCTOR=1 \
		${MAKE_ARGS} install install-man \
		${PORT_OPTIONS:MDOCS:S/DOCS/install-html/}

post-install-CONTRIB-on:
	@${ECHO_MSG} "===> Installing contributed scripts"
	${MKDIR} ${STAGEDIR}${PREFIX}/share/git-core/contrib
	${RM} ${WRKSRC}/contrib/credential/netrc/test.netrc.gpg
	${CP} -R ${WRKSRC}/contrib/* ${STAGEDIR}${PREFIX}/share/git-core/contrib
	${RM} -r ${STAGEDIR}${PREFIX}/share/git-core/contrib/buildsystems \
		${STAGEDIR}${PREFIX}/share/git-core/contrib/libgit-rs \
		${STAGEDIR}${PREFIX}/share/git-core/contrib/libgit-sys \
		${STAGEDIR}${PREFIX}/share/git-core/contrib/credential/libsecret/git-credential-libsecret
	${FIND} ${STAGEDIR}${PREFIX}/share/git-core/contrib \
		\( -name .gitignore -o -name meson.build -o -name '*.bak' \
		-o -name '*.o' \) -delete

post-install-GITWEB-on:
	${MKDIR} ${STAGEDIR}${ETCDIR}
	${INSTALL_DATA} ${WRKDIR}/gitweb.conf \
		${STAGEDIR}${ETCDIR}/gitweb.conf.sample

post-install-LIBSECRET-on:
	${INSTALL_PROGRAM} \
		${WRKSRC}/contrib/credential/libsecret/git-credential-libsecret \
		${STAGEDIR}${PREFIX}/libexec/git-core/

.elif ${SUBPORT} == gui

do-build:
	cd ${WRKSRC}/git-gui && ${DO_MAKE_BUILD} all
	cd ${WRKSRC}/gitk-git && ${DO_MAKE_BUILD} all

do-install:
.for d in git-gui gitk-git
	cd ${WRKSRC}/${d} && ${SETENVI} ${WRK_ENV} ${MAKE_ENV} \
		${FAKEROOT} ${MAKE_CMD} ${MAKE_FLAGS} ${MAKEFILE} \
		${MAKE_ARGS} ${INSTALL_TARGET}
.endfor
	${INSTALL_DATA} ${WRKDIR}/man1/git-citool.1 \
		${STAGEDIR}${PREFIX}/share/man/man1/
	${INSTALL_DATA} ${WRKDIR}/man1/git-gui.1 \
		${STAGEDIR}${PREFIX}/share/man/man1/
	${INSTALL_DATA} ${WRKDIR}/man1/gitk.1 \
		${STAGEDIR}${PREFIX}/share/man/man1/

.elif ${SUBPORT} == cvs

do-install:
	${MKDIR} ${STAGEDIR}${PREFIX}/libexec/git-core
	${INSTALL_SCRIPT} ${WRKSRC}/git-cvsserver ${STAGEDIR}${PREFIX}/bin
	${INSTALL_SCRIPT} ${WRKSRC}/git-cvsexportcommit \
		${STAGEDIR}${PREFIX}/libexec/git-core/
	${INSTALL_SCRIPT} ${WRKSRC}/git-cvsimport \
		${STAGEDIR}${PREFIX}/libexec/git-core/
	${INSTALL_SCRIPT} ${WRKSRC}/git-cvsserver \
		${STAGEDIR}${PREFIX}/libexec/git-core/
	${INSTALL_DATA} ${WRKDIR}/man1/git-cvsimport.1 \
		${STAGEDIR}${PREFIX}/share/man/man1/
	${INSTALL_DATA} ${WRKDIR}/man1/git-cvsexportcommit.1 \
		${STAGEDIR}${PREFIX}/share/man/man1/
	${INSTALL_DATA} ${WRKDIR}/man1/git-cvsserver.1 \
		${STAGEDIR}${PREFIX}/share/man/man1/
	${INSTALL_DATA} ${WRKDIR}/man7/gitcvs-migration.7 \
		${STAGEDIR}${PREFIX}/share/man/man7/

.elif ${SUBPORT} == p4

do-install:
	${MKDIR} ${STAGEDIR}${PREFIX}/libexec/git-core
	${INSTALL_SCRIPT} ${WRKSRC}/git-p4 \
		${STAGEDIR}${PREFIX}/libexec/git-core/
	${INSTALL_DATA} ${WRKDIR}/man1/git-p4.1 \
		${STAGEDIR}${PREFIX}/share/man/man1/

.elif ${SUBPORT} == svn

do-install:
	${MKDIR} ${STAGEDIR}${PREFIX}/libexec/git-core
	${INSTALL_SCRIPT} ${WRKSRC}/git-svn \
		${STAGEDIR}${PREFIX}/libexec/git-core/
	${INSTALL_DATA} ${WRKDIR}/man1/git-svn.1 \
		${STAGEDIR}${PREFIX}/share/man/man1/
.endif

.include <bsd.port.mk>
