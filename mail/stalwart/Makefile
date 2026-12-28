PORTNAME=	stalwart
DISTVERSIONPREFIX=	v
DISTVERSION=	1.4.0
CATEGORIES=	mail

MAINTAINER=	jsi@jules.de
COMMENT=	Mail and collaboration server with JMAP, IMAP and SMTP
WWW=		https://stalw.art/

# The source distfile always contains code under the Stalwart Enterprise
# License, which does not permit redistribution, so it must not be mirrored.
# Without ENTERPRISE that code is stripped before the build (see
# post-patch-ENTERPRISE-off), so the package may be.
LICENSE=				AGPL-3.0-only LicenseRef-SEL
LICENSE_COMB=				multi
LICENSE_NAME_LicenseRef-SEL=		Stalwart Enterprise License 3.0
LICENSE_FILE_AGPL-3.0-only=		${WRKSRC}/LICENSES/AGPL-3.0-only.txt
LICENSE_FILE_LicenseRef-SEL=		${WRKSRC}/LICENSES/LicenseRef-SEL.txt
LICENSE_PERMS_LicenseRef-SEL=		pkg-mirror auto-accept
LICENSE_DISTFILES_LicenseRef-SEL=	${DISTNAME}${EXTRACT_SUFX}

BROKEN_i386=	rustc-LLVM ERROR: out of memory

BUILD_DEPENDS=	bindgen:devel/rust-bindgen-cli
LIB_DEPENDS=	libzstd.so:archivers/zstd

USES=		cpe cargo llvm:build,noexport
CPE_VENDOR=	stalw
USE_GITHUB=	yes
GH_ACCOUNT=	stalwartlabs
USE_RC_SUBR=	stalwart

CARGO_FEATURES=	--no-default-features
CARGO_INSTALL_PATH=	crates/main
# LTO (from the framework and upstream's release profile) with one codegen
# unit needs more memory for the final binary than the package builders
# have: rustc is killed.  LTO_UNSAFE only turns off the framework's LTO, so
# turn off upstream's as well.
LTO_UNSAFE=	yes
CARGO_ENV=	CARGO_PROFILE_RELEASE_CODEGEN_UNITS=16 \
		CARGO_PROFILE_RELEASE_LTO=false \
		LIBCLANG_PATH=${LLVM_PREFIX}/lib \
		ROCKSDB_INCLUDE_DIR=${LOCALBASE}/include

SUB_FILES=	pkg-message
SUB_LIST=	USERS=${USERS} \
		GROUPS=${GROUPS}

OPTIONS_DEFINE=		ENTERPRISE EXCHANGE
OPTIONS_DEFAULT=	EXCHANGE KEEP SQLITE POSTGRES MYSQL ROCKSDB S3 REDIS
OPTIONS_MULTI=		BACKENDS
OPTIONS_MULTI_BACKENDS=	SQLITE POSTGRES MYSQL ROCKSDB S3 REDIS AZURE \
			FOUNDATIONDB KEEP
OPTIONS_EXCLUDE_armv6=	ROCKSDB
OPTIONS_EXCLUDE_armv7=	ROCKSDB
OPTIONS_EXCLUDE_i386=	ROCKSDB
OPTIONS_EXCLUDE_powerpc=	ROCKSDB
OPTIONS_SUB=		yes

AZURE_DESC=		Enable Azure storage backend
BACKENDS_DESC=		Database and storage backends
ENTERPRISE_DESC=	Enable Enterprise features (require license)
EXCHANGE_DESC=		Enable Microsoft Exchange protocols (EWS, MAPI, ActiveSync)
FOUNDATIONDB_DESC=	Enable FoundationDB backend (native client, 7.1 to 8.0)
KEEP_DESC=		Enable Stalwart Keep backend
MYSQL_DESC=		Enable MySQL backend
POSTGRES_DESC=		Enable PostgreSQL backend
REDIS_DESC=		Enable Redis backend
ROCKSDB_DESC=		Enable RocksDB backend
S3_DESC=		Enable S3 storage backend
SQLITE_DESC=		Enable SQLite backend

AZURE_VARS=		CARGO_FEATURES+=azure
ENTERPRISE_USES_OFF=	python:patch,env
ENTERPRISE_VARS=	CARGO_FEATURES+=enterprise \
			LICENSE_PERMS_LicenseRef-SEL=none
EXCHANGE_VARS=		CARGO_FEATURES+=exchange
# Stalwart's own FoundationDB client; it does not use libfdb_c.  The port
# builds the whole workspace, so the feature has to be qualified with the
# package name (see upstream's compile documentation).
FOUNDATIONDB_VARS=	CARGO_FEATURES+=stalwart/foundationdb
KEEP_VARS=		CARGO_FEATURES+=keep
MYSQL_VARS=		CARGO_FEATURES+=mysql
POSTGRES_VARS=		CARGO_FEATURES+=postgres
REDIS_VARS=		CARGO_FEATURES+=redis
ROCKSDB_LIB_DEPENDS=	librocksdb.so:databases/rocksdb
ROCKSDB_VARS=		CARGO_FEATURES+=rocks
S3_VARS=		CARGO_FEATURES+=s3
SQLITE_VARS=		CARGO_FEATURES+=sqlite

.include <bsd.port.options.mk>

USERS=	stalwart
GROUPS=	stalwart

# librocksdb-sys comes from a git snapshot without the bundled RocksDB
# submodule.  Its build script runs "git submodule update" unless it finds
# rocksdb/AUTHORS; the port links the system librocksdb instead.
post-patch:
	@${MKDIR} ${WRKSRC_crate_librocksdb-sys}/librocksdb-sys/rocksdb
	@${TOUCH} ${WRKSRC_crate_librocksdb-sys}/librocksdb-sys/rocksdb/AUTHORS

# Strip the code under the Stalwart Enterprise License (whole files and
# SPDX-tagged snippets) with upstream's own script, so that the resulting
# binary is AGPLv3 only.
post-patch-ENTERPRISE-off:
	@${PYTHON_CMD} ${WRKSRC}/resources/scripts/ossify.py ${WRKSRC}/crates

post-install:
	@${MKDIR} ${STAGEDIR}${ETCDIR}
	@${MKDIR} ${STAGEDIR}/var/db/stalwart
	@${MKDIR} ${STAGEDIR}/var/log/stalwart

.include <bsd.port.mk>
