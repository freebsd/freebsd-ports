PORTNAME=	openssl
DISTVERSION=	3.5.9
CATEGORIES=	security
MASTER_SITES=	https://www.openssl.org/source/ \
		https://github.com/openssl/openssl/releases/download/${DISTNAME}/
PKGNAMESUFFIX=	-fips

MAINTAINER=	gordon@FreeBSD.org
COMMENT=	OpenSSL FIPS 140-3 validated provider module (CMVP cert 5586)
WWW=		https://www.openssl.org/

LICENSE=	APACHE20
LICENSE_FILE=	${WRKSRC}/LICENSE.txt

USES=		cpe perl5
USE_PERL5=	build

# Install locations kept apart from security/openssl*, which install their
# own (non-validated) fips.so and fipsmodule.cnf.
FIPS_MODULESDIR=	${PREFIX}/lib/${PKGBASE}
FIPS_CONFDIR=		${PREFIX}/etc/${PKGBASE}

MAKE_ARGS=	MODULESDIR=${FIPS_MODULESDIR}
INSTALL_TARGET=	install_fips

SUB_FILES=	pkg-message
SUB_LIST=	FIPS_CONFDIR=${FIPS_CONFDIR} \
		FIPS_MODULESDIR=${FIPS_MODULESDIR}
PLIST_SUB=	FIPS_CONFDIR=${FIPS_CONFDIR:S,^${PREFIX}/,,} \
		FIPS_MODULESDIR=${FIPS_MODULESDIR:S,^${PREFIX}/,,}

# The version is pinned to the one covered by the CMVP certificate.
PORTSCOUT=	ignore:1

# Build per Section 11.1 of the FIPS 140-3 Security Policy (CMVP #5586):
#
#   ./Configure enable-fips && make && make install_fips
#
# Do not add patches, extra Configure options, or CFLAGS/LDFLAGS here.
# Any change to how the module is built takes it outside the validation.
# The ports CFLAGS/LDFLAGS are kept out of Configure's environment for
# the same reason.  --prefix and --openssldir only choose install
# locations.
#
# Configure guesses its target from "uname -m", which says "powerpc" on
# powerpc64 and powerpc64le too, so it picks the 32-bit BSD-ppc there.
# Name the target on those architectures, as INSTALL.md describes.
OPENSSL_TARGET_powerpc64=	BSD-ppc64
OPENSSL_TARGET_powerpc64le=	BSD-ppc64le

do-configure:
	cd ${WRKSRC} && ${SETENV} -u CC -u CFLAGS -u CPPFLAGS -u CXXFLAGS \
		-u LDFLAGS -u LDLIBS PERL=${PERL} \
		${PERL} ./Configure ${OPENSSL_TARGET_${ARCH}} enable-fips \
		--prefix=${PREFIX} --openssldir=${FIPS_CONFDIR}

# Fail if Configure built anything other than the compliant module:
# - Section 11.1(c): the run-time security checks must not be disabled
#   (OPENSSL_NO_FIPS_SECURITYCHECKS).
# - The power-up self-tests (fips-post) must not be disabled.
# - README-FIPS: enable-fips-jitter makes the module non-compliant.
post-configure:
	@cd ${WRKSRC} && ${PERL} -I. -Mconfigdata -e \
		'exit(grep { exists $$disabled{$$_} } qw(fips fips-securitychecks fips-post));' || \
		{ ${ECHO_MSG} "===> FIPS provider, security checks or self-tests disabled"; ${FALSE}; }
	@cd ${WRKSRC} && ${PERL} -I. -Mconfigdata -e \
		'exit(!exists $$disabled{"fips-jitter"});' || \
		{ ${ECHO_MSG} "===> fips-jitter is enabled (not compliant)"; ${FALSE}; }

# install_fips copies fips.so and the fipsmodule.cnf built with it.
# fips.so must not be stripped or changed after the build: the
# integrity check is an HMAC-SHA2-256 over the file, and fipsmodule.cnf
# holds the expected value (module-mac).  Check that the staged files
# are byte-for-byte what the build produced, and that the module-mac
# in fipsmodule.cnf matches the staged fips.so.
post-install:
	cmp ${WRKSRC}/providers/fips.so ${STAGEDIR}${FIPS_MODULESDIR}/fips.so
	cmp ${WRKSRC}/providers/fipsmodule.cnf \
		${STAGEDIR}${FIPS_CONFDIR}/fipsmodule.cnf
	${WRKSRC}/util/wrap.pl ${WRKSRC}/apps/openssl fipsinstall -verify \
		-module ${STAGEDIR}${FIPS_MODULESDIR}/fips.so \
		-in ${STAGEDIR}${FIPS_CONFDIR}/fipsmodule.cnf

# Load the staged module, which runs its power-up self-tests, and show
# its name, version and status (Section 11.1(a) step 2).
do-test:
	${SED} -e 's|%%FIPS_CONFDIR%%|${STAGEDIR}${FIPS_CONFDIR}|g' \
		-e 's|%%FIPS_MODULESDIR%%|${STAGEDIR}${FIPS_MODULESDIR}|g' \
		${FILESDIR}/openssl-fips-test.cnf.in > ${WRKDIR}/openssl-fips-test.cnf
	${SETENV} OPENSSL_CONF=${WRKDIR}/openssl-fips-test.cnf \
		OPENSSL_MODULES=${STAGEDIR}${FIPS_MODULESDIR} \
		${WRKSRC}/util/wrap.pl ${WRKSRC}/apps/openssl list -providers
	${SETENV} OPENSSL_CONF=${WRKDIR}/openssl-fips-test.cnf \
		OPENSSL_MODULES=${STAGEDIR}${FIPS_MODULESDIR} \
		${WRKSRC}/util/wrap.pl ${WRKSRC}/apps/openssl list -providers | \
		${GREP} -A3 '^  fips$$' | ${GREP} -q 'version: ${DISTVERSION}$$'

.include <bsd.port.mk>
