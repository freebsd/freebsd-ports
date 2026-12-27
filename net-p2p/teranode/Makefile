PORTNAME=	teranode
DISTVERSIONPREFIX=	v
DISTVERSION=	0.16.1
CATEGORIES=	net-p2p

MAINTAINER=	robak@FreeBSD.org
COMMENT=	Scalable node software for BSV blockchain
WWW=		https://github.com/bsv-blockchain/teranode

LICENSE=	APACHE20 BSD2CLAUSE BSD3CLAUSE BSL ISCL MIT MPL20 OPENBSV \
		OPENBSV5 OPENBSV6
LICENSE_COMB=	multi
LICENSE_NAME_OPENBSV=	Open BSV License (BDK)
LICENSE_NAME_OPENBSV5=	Open BSV License Version 5
LICENSE_NAME_OPENBSV6=	Open BSV License Version 6
LICENSE_FILE_MIT=	${WRKSRC_bsv}/src/secp256k1/COPYING
LICENSE_FILE_OPENBSV=	${WRKSRC_bdk}/LICENCE.txt
LICENSE_FILE_OPENBSV5=	${WRKSRC_bsv}/LICENSE
LICENSE_FILE_OPENBSV6=	${WRKSRC}/LICENSE
LICENSE_PERMS_OPENBSV=	dist-mirror dist-sell pkg-mirror pkg-sell auto-accept
LICENSE_PERMS_OPENBSV5=	dist-mirror dist-sell pkg-mirror pkg-sell auto-accept
LICENSE_PERMS_OPENBSV6=	dist-mirror dist-sell pkg-mirror pkg-sell auto-accept

ONLY_FOR_ARCHS=	aarch64 amd64
ONLY_FOR_ARCHS_REASON=	upstream only supports amd64 and aarch64

BUILD_DEPENDS=	${LOCALBASE}/lib/libboost_thread.a:devel/boost-libs

USES=		cmake:indirect compiler:c++20-lang go:1.27+,modules ssl:build
USE_GITHUB=	nodefault
# BDK's cgo bindings need libGoBDK built from bitcoin-sv/bdk (module/gobdk/v1.4.0)
# against its pinned bitcoin-sv commit (DEFAULT_BITCOIN_SV_COMMIT).
GH_TUPLE=	bitcoin-sv:bdk:8a4e1d3ddb16cbb2b3a98f82ea1ee6ff19a297e9:bdk \
		bitcoin-sv:bitcoin-sv:6504a3aff65ba97c0f6c80962b033e35ecbfed4b:bsv
USE_RC_SUBR=	teranode

CMAKE_ARGS=	-DBSV_ROOT=${WRKSRC_bsv} \
		-DCUSTOM_GOBDK_OS_ARCH=freebsd_${_BDK_GOARCH} \
		-DCUSTOM_SYSTEM_OS_NAME=FreeBSD \
		-DOPENSSL_CRYPTO_LIBRARY=${OPENSSLLIB}/libcrypto.a \
		-DOPENSSL_INCLUDE_DIR=${OPENSSLINC} \
		-DOPENSSL_ROOT_DIR=${OPENSSLBASE} \
		-DOPENSSL_SSL_LIBRARY=${OPENSSLLIB}/libssl.a
CMAKE_ON=	BDK_BUILD_MODULES BDK_BUILD_UNIVALUE BDK_KEEP_INSTALL_PREFIX \
		BUILD_MODULE_GOLANG OPENSSL_USE_STATIC_LIBS
CMAKE_OFF=	BDK_BUILD_CORE_ONLY BDK_BUILD_CORE_TESTS BDK_BUILD_LEVELDB \
		BDK_INSTALL_BSV_HEADERS BDK_INSTALL_CORE_ARCHIVE \
		BUILD_MODULE_GOLANG_INSTALL_INSOURCE BUILD_MODULE_RUST \
		BUILD_MODULE_RUST_INSTALL_INSOURCE

GO_MODULE=	github.com/bsv-blockchain/teranode
GO_ENV+=	SETTINGS_CONTEXT=test
GO_TARGET=	./cmd/teranodecli:${PORTNAME}-cli .:${PORTNAME}
GO_BUILDFLAGS+=	-ldflags "${_GO_STRIP_FLAG} -X main.version=${DISTVERSIONPREFIX}${DISTVERSION} -X main.commit=${_GIT_COMMIT}"
GO_TESTTARGET=	./errors/... ./settings/... ./services/validator/...
GO_TESTFLAGS+=	-short -tags testtxmetacache
CGO_LDFLAGS+=	-L${_BDK_BUILDDIR}/x64/${_BDK_BUILDTYPE}

SUB_FILES=	pkg-message
SUB_LIST=	PGSQL_DEFAULT=${PGSQL_DEFAULT}

PATCH_WRKSRC=	${WRKSRC_bdk}

USERS=		teranode
GROUPS=		teranode

_BDK_BUILDDIR=	${WRKDIR}/bdk-build
_BDK_BUILDTYPE=	${CMAKE_BUILD_TYPE:tl}
_BDK_GOARCH=	${ARCH:S/aarch64/arm64/}
# Licenses of the bitcoin-sv code linked statically through libGoBDK
_BSV_NOTICES=	LICENSE src/crypto/ctaes/COPYING src/secp256k1/COPYING \
		src/univalue/COPYING
_GIT_COMMIT=	807f1be
_GO_STRIP_FLAG=	${"${WITH_DEBUG:D1}${WITH_DEBUGINFO:D1}" != "":?:-s}

post-extract:
	${MKDIR} ${WRKSRC}/ui/dashboard/build
	${CP} ${FILESDIR}/dashboard-index.html ${WRKSRC}/ui/dashboard/build/index.html
	${CP} ${FILESDIR}/dashboard-index.html ${WRKSRC}/ui/dashboard/build/200.html

post-patch:
	${PATCH} -d ${WRKSRC}/vendor/github.com/bsv-blockchain/go-alert-system \
		-p1 -s < ${FILESDIR}/extra-patch-go-alert-system

# Build only the MergeGoBDK static archive (skipping C++ examples/benchmarks).
pre-build:
	${SETENVI} ${WRK_ENV} ${CONFIGURE_ENV} ${CMAKE_BIN} \
		-S ${WRKSRC_bdk} -B ${_BDK_BUILDDIR} ${CMAKE_ARGS}
	${SETENVI} ${WRK_ENV} ${MAKE_ENV} ${CMAKE_BIN} \
		--build ${_BDK_BUILDDIR} --target MergeGoBDK \
		--parallel ${MAKE_JOBS_NUMBER}

post-install:
	${MKDIR} ${STAGEDIR}${ETCDIR} \
		${STAGEDIR}${PREFIX}/etc/newsyslog.conf.d \
		${STAGEDIR}${DATADIR} \
		${STAGEDIR}/var/db/teranode \
		${STAGEDIR}/var/log/teranode
	${INSTALL_DATA} ${WRKSRC}/settings.conf \
		${STAGEDIR}${ETCDIR}/settings.conf.sample
	${CAT} ${FILESDIR}/settings.freebsd.conf \
		>> ${STAGEDIR}${ETCDIR}/settings.conf.sample
	${INSTALL_DATA} ${FILESDIR}/teranode.newsyslog \
		${STAGEDIR}${PREFIX}/etc/newsyslog.conf.d/teranode.conf.sample
	(${PRINTF} '=== %s ===\n' "Boost and OpenSSL (statically linked)"; \
	${PRINTF} '%s\n' "Boost: Boost Software License 1.0," \
		"https://www.boost.org/LICENSE_1_0.txt" \
		"OpenSSL: Apache License 2.0," \
		"https://www.openssl.org/source/license.html"; \
	${PRINTF} '\n\n=== %s ===\n' bitcoin-sv/bdk/LICENCE.txt; \
	${CAT} ${WRKSRC_bdk}/LICENCE.txt; \
	${PRINTF} '\n\n'; \
	cd ${WRKSRC_bsv} && for f in ${_BSV_NOTICES}; do \
		${PRINTF} '=== bitcoin-sv/bitcoin-sv/%s ===\n' "$$f"; \
		${CAT} "$$f" || exit 1; \
		${PRINTF} '\n\n'; \
	done) > ${STAGEDIR}${DATADIR}/THIRD_PARTY_NOTICES.txt
	(cd ${WRKSRC}/vendor && \
	${FIND} . -type f \( -iname 'licen[cs]e*' -o -iname 'copying*' \
		-o -iname 'copyright*' -o -iname 'notice*' \
		-o -iname 'patents*' \) \
		! -name '*.go' ! -name '*.sh' | \
	${SETENV} LC_ALL=C ${SORT} | \
	while read -r f; do \
		${PRINTF} '=== %s ===\n' "$${f#./}"; \
		${CAT} "$$f"; \
		${PRINTF} '\n\n'; \
	done >> ${STAGEDIR}${DATADIR}/THIRD_PARTY_NOTICES.txt)

.include <bsd.port.mk>
