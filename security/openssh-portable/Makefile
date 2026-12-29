PORTNAME=	openssh
DISTVERSION=	10.7p2
# Remove for p3; they mis-versioned p1 as p2 and p2 tarball stills uses p1.
WRKSRC=		${WRKDIR}/openssh-10.7p1
PORTREVISION=	0
PORTEPOCH=	1
CATEGORIES=	security
MASTER_SITES=	OPENBSD/OpenSSH/portable
PKGNAMESUFFIX?=	-portable

MAINTAINER=	bdrewery@FreeBSD.org
COMMENT=	Portable OpenSSH
WWW=		https://www.openssh.com/portable.html

LICENSE=	OPENSSH
LICENSE_NAME=	OpenSSH Licenses
LICENSE_FILE=	${WRKSRC}/LICENCE
LICENSE_PERMS=	dist-mirror dist-sell pkg-mirror pkg-sell auto-accept

FLAVORS=			default hpn gssapi
USES=			autoreconf compiler:c11 cpe localbase ncurses \
			pkgconfig

CONFLICTS?=		openssh-3.* ssh-1.* ssh2-3.* openssh-portable-devel

GNU_CONFIGURE=		yes
GNU_CONFIGURE_MANPREFIX=	${PREFIX}/share
CONFIGURE_ARGS=		--prefix=${PREFIX} \
			--without-zlib-version-check \
			--with-mantype=man

ETCOLD=			${PREFIX}/etc

CPE_VENDOR=		openbsd
CPE_VERSION=		${DISTVERSION:C/p[0-9]+$//}
CPE_UPDATE=		${DISTVERSION:C/^[0-9.]+//}

default_CONFLICTS_INSTALL=	openssh-portable-hpn openssh-portable-gssapi \
				openssh-portable-x509
hpn_CONFLICTS_INSTALL=		openssh-portable openssh-portable-gssapi \
				openssh-portable-x509
hpn_PKGNAMESUFFIX=		-portable-hpn
gssapi_CONFLICTS_INSTALL=	openssh-portable openssh-portable-hpn \
				openssh-portable-x509
gssapi_PKGNAMESUFFIX=		-portable-gssapi

OPTIONS_DEFINE=		DOCS PAM TCP_WRAPPERS LIBEDIT BSM \
			HPN KERB_GSSAPI \
			LDNS_EXPERIMENTAL NONECIPHER FIDO_U2F BLOCKLISTD OPENSSL
OPTIONS_DEFAULT=	BLOCKLISTD LIBEDIT PAM TCP_WRAPPERS FIDO_U2F OPENSSL
.if ${FLAVOR:U} == hpn
OPTIONS_DEFAULT+=	HPN NONECIPHER
.endif
.if ${FLAVOR:U} == gssapi
OPTIONS_DEFAULT+=	KERB_GSSAPI MIT
.endif
OPTIONS_RADIO=		KERBEROS
OPTIONS_RADIO_KERBEROS=	MIT HEIMDAL HEIMDAL_BASE
TCP_WRAPPERS_DESC=	tcp_wrappers support
BSM_DESC=		OpenBSM Auditing
KERB_GSSAPI_DESC=	Kerberos/GSSAPI patch (req: GSSAPI)
HPN_DESC=		HPN-SSH patch
LDNS_EXPERIMENTAL_DESC=	DNSSEC validation via LDNS (experimental)
HEIMDAL_DESC=		Heimdal Kerberos (security/heimdal)
HEIMDAL_BASE_DESC=	Heimdal Kerberos (base)
MIT_DESC=		MIT Kerberos (security/krb5)
NONECIPHER_DESC=	NONE Cipher support
FIDO_U2F_DESC=		FIDO/U2F support (security/libfido2)
BLOCKLISTD_DESC=	FreeBSD blocklistd(8) support
OPENSSL_DESC=		Use OpenSSL crypto (disabling is experimental)

OPTIONS_SUB=		yes

PAM_EXTRA_PATCHES=	${FILESDIR}/extra-patch-pam-sshd_config

TCP_WRAPPERS_EXTRA_PATCHES=${FILESDIR}/extra-patch-tcpwrappers

LDNS_EXPERIMENTAL_CONFIGURE_WITH=	experimental-ldns=${LOCALBASE}
LDNS_EXPERIMENTAL_LIB_DEPENDS=	libldns.so:dns/ldns

HPN_CONFIGURE_WITH=		hpn
NONECIPHER_CONFIGURE_WITH=	nonecipher

MIT_LIB_DEPENDS=		libkrb5.so.3:security/krb5
HEIMDAL_LIB_DEPENDS=		libkrb5.so.26:security/heimdal

PAM_CONFIGURE_WITH=	pam
TCP_WRAPPERS_CONFIGURE_WITH=	tcp-wrappers

LIBEDIT_CONFIGURE_WITH=	libedit
LIBEDIT_USES=		libedit
BSM_CONFIGURE_ON=	--with-audit=bsm

FIDO_U2F_LIB_DEPENDS=	libfido2.so:security/libfido2
FIDO_U2F_CONFIGURE_ON=	--with-security-key-builtin
FIDO_U2F_CONFIGURE_OFF=	--disable-security-key

BLOCKLISTD_EXTRA_PATCHES=	${FILESDIR}/extra-patch-blocklistd

OPENSSL_CONFIGURE_ON=	--with-ssl-engine
OPENSSL_CONFIGURE_OFF=	--without-openssl
OPENSSL_USES=		ssl

ETCDIR?=		${PREFIX}/etc/ssh

.include <bsd.port.pre.mk>

PATCH_SITES+=	http://mirror.shatow.net/freebsd/${PORTNAME}/:DEFAULT,hpn,gsskex

.if ${OPSYS} == FreeBSD && ${OSVERSION} < 1500000
BLOCKLISTD_EXTRA_PATCHES=	${FILESDIR}/extra-patch-blacklistd
.endif

.if ${FLAVOR:U} == hpn || ${PORT_OPTIONS:MHPN} || ${PORT_OPTIONS:MNONECIPHER}
DEPRECATED=	HPN patch is deprecated. Removed in base in 2016, and does not match official HPN-SSH implementation
EXPIRATION_DATE=2026-10-01
PKGMESSAGE=	${PKGDIR}/pkg-message.hpn
.endif

# Must add this patch before HPN due to conflicts
.if !${PORT_OPTIONS:MBLOCKLISTD}
.  if ${PORT_OPTIONS:MHPN} || ${PORT_OPTIONS:MNONECIPHER}
# Needed glue for applying HPN patch without conflict
.    if ${OPSYS} == FreeBSD && ${OSVERSION} < 1500000
EXTRA_PATCHES+=	${FILESDIR}/extra-patch-no-blacklistd-hpn-glue
.    else
EXTRA_PATCHES+=	${FILESDIR}/extra-patch-no-blocklistd-hpn-glue
.    endif
.  endif
.endif

# Must add this patch before HPN due to conflicts
.if ${PORT_OPTIONS:MKERB_GSSAPI} || ${FLAVOR:U} == gssapi
BROKEN=	KERB_GSSAPI No patch for ${DISTVERSION} yet
.  if ${PORT_OPTIONS:MHPN} || ${PORT_OPTIONS:MNONECIPHER}
# Needed glue for applying HPN patch without conflict
EXTRA_PATCHES+=	${FILESDIR}/extra-patch-hpn-gss-glue
.  endif
# - See https://sources.debian.org/data/main/o/openssh-gssapi/ for which subdir to
# pull from.
GSSAPI_DEBIAN_VERSION=	10.6p2
GSSAPI_DEBIAN_SUBDIR=	${GSSAPI_DEBIAN_VERSION:U${DISTVERSION}}-2
# - Debian does not use a versioned filename so we trick fetch to make one for
# us with the ?<anything>=/ trick.
PATCH_SITES+=	https://sources.debian.org/data/main/o/openssh-gssapi/1:${GSSAPI_DEBIAN_SUBDIR}/debian/patches/gssapi.patch?dummy=/:gsskex
# Bump this when updating the patch location
GSSAPI_DISTVERSION=	10.6p2
PATCHFILES+=	openssh-${GSSAPI_DISTVERSION:U${DISTVERSION}}-gsskex-all-debian-rh-${GSSAPI_DISTVERSION}.patch:-p1:gsskex
EXTRA_PATCHES+=	${FILESDIR}/extra-patch-gssapi-kexgssc.c
EXTRA_PATCHES+=	${FILESDIR}/extra-patch-gssapi-kexgsss.c
.endif

.if ${PORT_OPTIONS:MBLOCKLISTD}
.  if ${OPSYS} == FreeBSD && ${OSVERSION} < 1500000
CONFIGURE_LIBS+=	-lblacklist
.  else
CONFIGURE_LIBS+=	-lblocklist
.  endif
.endif

# https://www.psc.edu/hpn-ssh https://github.com/rapier1/openssh-portable/tree/hpn-openssl1.1-7_7_P1
.if ${PORT_OPTIONS:MHPN} || ${PORT_OPTIONS:MNONECIPHER}
#BROKEN=			HPN: Not yet updated for ${DISTVERSION} yet.
PORTDOCS+=		HPN-README
HPN_VERSION=		14v15
HPN_DISTVERSION=	7.7p1
#PATCH_SITES+=		SOURCEFORGE/hpnssh/HPN-SSH%20${HPN_VERSION}%20${HPN_DISTVERSION}/:hpn
#PATCHFILES+=		${PORTNAME}-${HPN_DISTVERSION}-hpnssh${HPN_VERSION}.diff.gz:-p1:hpn
.  if ${OPSYS} == FreeBSD && ${OSVERSION} < 1500000
EXTRA_PATCHES+=		${FILESDIR}/extra-patch-blacklist-hpn:-p2
.  else
EXTRA_PATCHES+=		${FILESDIR}/extra-patch-hpn:-p2
.  endif
.elif !${PORT_OPTIONS:MHPN} && !${PORT_OPTIONS:MNONECIPHER}
# Apply compatibility patch
EXTRA_PATCHES+=		${FILESDIR}/extra-patch-hpn-compat
.endif

CONFIGURE_ARGS+=	--disable-utmp --disable-wtmp --disable-wtmpx --without-lastlog

# Keep this last
EXTRA_PATCHES+=		${FILESDIR}/extra-patch-version-addendum

.if ${PORT_OPTIONS:MHEIMDAL_BASE} && ${PORT_OPTIONS:MKERB_GSSAPI}
BROKEN=		KERB_GSSAPI Requires either MIT or HEMIDAL, does not build with base Heimdal currently
.endif

.if ${PORT_OPTIONS:MHEIMDAL_BASE} && !exists(/usr/lib/libkrb5.so)
IGNORE=		you have selected HEIMDAL_BASE but do not have heimdal installed in base
.endif

.if ${PORT_OPTIONS:MMIT} || ${PORT_OPTIONS:MHEIMDAL} || ${PORT_OPTIONS:MHEIMDAL_BASE}
.	if ${PORT_OPTIONS:MHEIMDAL_BASE}
CONFIGURE_LIBS+=	-lgssapi_krb5
CONFIGURE_ARGS+=	--with-kerberos5=/usr
.	else
CONFIGURE_LIBS+=	-lgssapi_krb5
CONFIGURE_ARGS+=	--with-kerberos5=${LOCALBASE}
.	endif
.	if ${PORT_OPTIONS:MOPENSSL} && ${OPENSSLBASE} == "/usr"
CONFIGURE_ARGS+=	--without-rpath
LDFLAGS=		# empty
.	endif
.else
.	if ${PORT_OPTIONS:MKERB_GSSAPI}
IGNORE=	KERB_GSSAPI requires one of MIT HEIMDAL or HEIMDAL_BASE
.	endif
.endif

.if ${PORT_OPTIONS:MOPENSSL} && ${OPENSSLBASE} != "/usr"
CONFIGURE_ARGS+=	--with-ssl-dir=${OPENSSLBASE}
.endif

EMPTYDIR=		/var/empty

USE_RC_SUBR=		openssh

# After all
CONFIGURE_ARGS+=	--sysconfdir=${ETCDIR} --with-privsep-path=${EMPTYDIR}
.if !empty(CONFIGURE_LIBS)
CONFIGURE_ARGS+=	--with-libs='${CONFIGURE_LIBS}'
.endif

CONFIGURE_ARGS+=	--with-xauth=${LOCALBASE}/bin/xauth

RC_SCRIPT_NAME=		openssh
VERSION_ADDENDUM_DEFAULT?=	${OPSYS}-${PKGNAME}

CFLAGS+=	${CFLAGS_${CHOSEN_COMPILER_TYPE}}
CFLAGS_gcc=	-Wno-stringop-truncation -Wno-stringop-overflow

SSH_ASKPASS_PATH?=	${LOCALBASE}/bin/ssh-askpass

post-patch:
	@${REINPLACE_CMD} \
	    -e 's|install: \(.*\) host-key check-config|install: \1|g' \
	    ${WRKSRC}/Makefile.in
	@${REINPLACE_CMD} \
	    -e 's|$$[{(]libexecdir[})]/ssh-askpass|${SSH_ASKPASS_PATH}|' \
	    ${WRKSRC}/Makefile.in ${WRKSRC}/configure.ac
	@${REINPLACE_CMD} \
	    -e 's|\(VersionAddendum\) none|\1 ${VERSION_ADDENDUM_DEFAULT}|' \
	    ${WRKSRC}/sshd_config
	@${REINPLACE_CMD} \
	    -e 's|%%SSH_VERSION_FREEBSD_PORT%%|${VERSION_ADDENDUM_DEFAULT}|' \
	    ${WRKSRC}/sshd_config.5
	@${ECHO_CMD} '#define SSH_VERSION_FREEBSD_PORT	"${VERSION_ADDENDUM_DEFAULT}"' >> \
		${WRKSRC}/version.h

post-configure-BLOCKLISTD-on:
.if ${OPSYS} == FreeBSD && ${OSVERSION} < 1500000
	@${ECHO_CMD} "#define USE_BLACKLIST 1" >> ${WRKSRC}/config.h
.else
	@${ECHO_CMD} "#define USE_BLOCKLIST 1" >> ${WRKSRC}/config.h
.endif

post-install:
	${MV} ${STAGEDIR}${ETCDIR}/moduli \
	    ${STAGEDIR}${ETCDIR}/moduli.sample
	${MV} ${STAGEDIR}${ETCDIR}/ssh_config \
	    ${STAGEDIR}${ETCDIR}/ssh_config.sample
	${MV} ${STAGEDIR}${ETCDIR}/sshd_config \
	    ${STAGEDIR}${ETCDIR}/sshd_config.sample
	${MKDIR} ${STAGEDIR}${ETCDIR}/ssh_config.d \
		 ${STAGEDIR}${ETCDIR}/sshd_config.d
.if ${PORT_OPTIONS:MHPN} || ${PORT_OPTIONS:MNONECIPHER}
	${MKDIR} ${STAGEDIR}${DOCSDIR}
	${INSTALL_DATA} ${WRKSRC}/HPN-README ${STAGEDIR}${DOCSDIR}
.endif

# percent test does not work unless user's $HOME is set properly.
SKIP_LTESTS=	percent

# A tempdir is used to avoid unix socket namelen issues.
# TEST_SSH_UNSAFE_PERMISSIONS is because /tmp is world-writable, but
# the actual test dir is not.
# Some TEST_SSH_* paths are passed in because test-exec.sh defaults to base
# versions for them due to being outside of PATH.
test: build
	@rtmp=$$(mktemp -dt ssh-regress); \
	${CHMOD} o-rx "$${rtmp}"; \
	trap "'${RM} $${rtmp}'; exit 1" 1 2 3 5 10 13 15; \
	${TAR} -cf - -C ${WRKSRC} . | ${TAR} -xf - -C $${rtmp}; \
	cd $${rtmp} && ${SETENV} -i \
		${MAKE_ENV:NHOME=*:NPATH=*} \
		TEST_SHELL=${SH} \
		${SUDO:DSUDO="${SUDO}"} \
		LOGNAME="${LOGNAME}" \
		HOME="$${rtmp}" \
		TEST_SSH_UNSAFE_PERMISSIONS=1 \
		TEST_SSH_TRACE=yes \
		TEST_SSH_FAIL_FATAL=yes \
		TEST_SSH_SFTPSERVER=$${rtmp}/sftp-server \
		TEST_SSH_SSHD_SESSION=$${rtmp}/sshd-session \
		TEST_SSH_SSHD_AUTH=$${rtmp}/sshd-auth \
		PATH=$${rtmp}:${PREFIX}/bin:${PREFIX}/sbin:${PATH} \
		${MAKE_CMD} ${MAKE_FLAGS} ${MAKEFILE} ${MAKE_ARGS} tests \
		BUILDDIR="$${rtmp}" \
		abs_top_srcdir="$${rtmp}" \
		abs_top_builddir="$${rtmp}" \
		.OBJDIR="$${rtmp}" \
		${LTESTS:DLTESTS="${LTESTS}"} \
		${SKIP_LTESTS:DSKIP_LTESTS="${SKIP_LTESTS}"}; \
	${RM} -R "$${rtmp}"

.include <bsd.port.post.mk>
