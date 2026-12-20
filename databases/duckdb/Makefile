PORTNAME=	duckdb
DISTVERSIONPREFIX=	v
DISTVERSION=	2.0.1
PORTREVISION=	1
CATEGORIES=	databases

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	In-process SQL OLAP database management system
WWW=		https://duckdb.org/ \
		https://github.com/duckdb/duckdb

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

LIB_DEPENDS=	libcurl.so:ftp/curl

USES=		cmake:testing compiler:c++11-lang cpe ssl
USE_GITHUB=	yes
GH_TUPLE=	\
		duckdb:duckdb-avro:4176191c961fe5c0763976b8b869e30ba0e93054:avro/extension/avro \
		duckdb:duckdb-aws:1b96925856ded7c9cbde7403fdb3d467d0cdf779:aws/extension/aws \
		duckdb:duckdb-azure:bf93a0af8f28fff67c0084c438d20124fd810948:azure/extension/azure \
		duckdb:ducklake:08089b16dc8a18ce04abb6efd87e25cb4d64803a:ducklake/extension/ducklake \
		duckdb:duckdb-encodings:2d1447a890302d9dff23ac7c8119ddce53ee65ff:encodings/extension/encodings \
		duckdb:duckdb-excel:81bb84b115b97cc4edec4827714cac80da0127e1:excel/extension/excel \
		duckdb:duckdb-fts:623ee80e0bd5a771347f7dd320915cc3ef2fb965:fts/extension/fts \
		duckdb:duckdb-httpfs:f71cfdb4bff85b9e15b1f3b842d9aa395aff0167:httpfs/extension/httpfs \
		duckdb:duckdb-iceberg:f979b5b28a044c49c38a26636ac01bc1f7047fa5:iceberg/extension/iceberg \
		duckdb:duckdb-inet:fe7f60bb60245197680fb07ecd1629a1dc3d91c8:inet/extension/inet \
		duckdb:duckdb-legacy-parser:bcdf276132fe3a09afcc707c1cdff39096989404:legacy_parser/extension/legacy_parser \
		duckdb:duckdb-postgres:8b9d0bbe8de4c57fb90d9e2530f9ce39f8c4baf3:postgres/extension/postgres_scanner \
		duckdb:duckdb-mysql:e04d8eef94c94e70c5d5663895610b1bb475d506:mysql/extension/mysql_scanner \
		duckdb:odbc-scanner:ef4382fbfcb238e3012373384ae4e1953f3736a3:odbc_scanner/extension/odbc_scanner \
		duckdb:duckdb-quack:3bc63c01f80a13d57ca02a721dd13908c1d934c1:quack/extension/quack \
		duckdb:duckdb-spatial:37bff11aea111375eca0acad7b37a7ac41896af9:spatial/extension/spatial \
		duckdb:duckdb-sqlite:ce0987fda4f6393231c6783ee32f72ab873a6d3e:sqlite/extension/sqlite_scanner \
		duckdb:database-connector:c305670b5729cc6dbda8d395eeb63b4d1487c064:sqlite_db_connector/extension/sqlite_scanner/database-connector \
		duckdb:duckdb-sqlsmith:00c4e5796c4e3e1f98ff4adec55d87326d2d2f3c:sqlsmith/extension/sqlsmith \
		duckdb:duckdb-vss:3685131eacaf0d467d430be5c4e5e7d1d483437a:vss/extension/vss
# the list of out-of-tree extensions is here: .github/config/out_of_tree_extensions.cmake

CXXFLAGS+=	-I${WRKSRC}/extension/inet/src/include
CXXFLAGS+=	-I${WRKSRC}/extension/sqlsmith/src/include # https://github.com/duckdb/duckdb/issues/13971
CXXFLAGS+=	-I${WRKSRC}/extension/fts/extension/fts/include # --""--
CXXFLAGS+=	-I${WRKSRC}/extension/httpfs/extension/httpfs/include # --""--
CMAKE_ON=	BUILD_SHARED_LIBS LINK_CORE_EXTENSIONS # since 2.0 BUILD_EXTENSIONS alone only builds the extensions, without linking them into libduckdb
CMAKE_OFF=	BUILD_UNITTESTS
CMAKE_ARGS=	-DOVERRIDE_GIT_DESCRIBE=v${DISTVERSION}-0-g0000000000
CMAKE_TESTING_ON=	BUILD_UNITTESTS # 1 test fails, Signal 11 during tests, see https://github.com/duckdb/duckdb/issues/13972
CMAKE_TESTING_TARGET=	${ALL_TARGET} # hack: works as empty target

BINARY_ALIAS=	git=false

OPTIONS_DEFINE=			TPCE
OPTIONS_DEFAULT=		TPCE
OPTIONS_GROUP=			EXTENSIONS
OPTIONS_GROUP_EXTENSIONS=	AUTOCOMPLETE DELTA ICU JSON PARQUET TPCDS TPCH # in-tree extensions (in extension/)
OPTIONS_GROUP_EXTENSIONS+=	${GH_TUPLE:C/.*extension\///:tu:N*/*} # out-of-tree extensions (from GH_TUPLE, excluding submodules)

DELTA_BROKEN=			Fetches from git during build
EXCEL_BROKEN=			https://bugs.freebsd.org/bugzilla/show_bug.cgi?id=292757
MYSQL_SCANNER_BROKEN=		https://github.com/duckdb/duckdb-mysql/issues/207
SQLSMITH_BROKEN=		https://github.com/duckdb/duckdb-sqlsmith/issues/66
AZURE_BROKEN=			Broken because of missing Azure C++ SDK in ports
ICEBERG_BROKEN=			Broken because of missing roaring dependency
QUACK_BROKEN=			Need to investigate

AVRO_LIB_DEPENDS=		libavro.so:devel/avro-c \
				libjansson.so:devel/jansson \
				libsnappy.so:archivers/snappy
AVRO_BROKEN=			requires custom fork of avro-c: duckdb/duckdb-avro-c
AWS_LIB_DEPENDS=		libaws-cpp-sdk-core.so:devel/aws-sdk-cpp
AWS_BROKEN=			need to investigate
ODBC_SCANNER_LIB_DEPENDS=	libodbc.so:databases/unixODBC
ODBC_SCANNER_BROKEN=		need to investigate

EXTENSIONS_DESC=		Extensions:

.for opt in ${OPTIONS_GROUP_EXTENSIONS}
.  if "${${opt}_BROKEN}" == ""
OPTIONS_DEFAULT+=	${opt}
.  endif
${opt}_DESC=		Build the ${opt} extension
DUCKDB_EXTENSIONS+=	${PORT_OPTIONS:M${opt}:S/${opt}/;${opt:tl}/}
${opt}_PLIST_FILES=	${PORT_OPTIONS:M${opt}:S/${opt}/lib\/lib${opt:tl}_extension.a/}
.endfor

CMAKE_ARGS+=	-DBUILD_EXTENSIONS="${DUCKDB_EXTENSIONS:tW:S/ //g:S/^;//}" \
		-DDUCKDB_MAJOR_VERSION=${PORTVERSION:R:R} \
		-DDUCKDB_MINOR_VERSION=${PORTVERSION:R:E} \
		-DDUCKDB_PATCH_VERSION=${PORTVERSION:E}
CMAKE_ARGS+=	-DSKIP_EXTENSIONS=jemalloc # temporary? see https://github.com/duckdb/duckdb/issues/14363#issuecomment-2412095766

SQLITE_SCANNER_CXXFLAGS=	-I${WRKSRC}/extension/sqlite_scanner/src/include # workaround for the header not being found
ENCODINGS_CXXFLAGS=		-I${WRKSRC}/extension/encodings/src/include # workaround for the header not being found
HTTPFS_CXXFLAGS=		-I${WRKSRC}/extension/httpfs/src/include # workaround for the header not being found
POSTGRES_SCANNER_USES=		localbase pgsql:18+
POSTGRES_SCANNER_CXXFLAGS=	-I${WRKSRC}/extension/postgres_scanner/src/include # workaround for the header not being found
POSTGRES_SCANNER_LDFLAGS=		-L${LOCALBASE}/lib -lpq # the static extension does not carry its libraries into the link
MYSQL_SCANNER_USES=		mysql:client
SPATIAL_LIB_DEPENDS=		libgdal.so:graphics/gdal \
				libproj.so:graphics/proj \
				libgeos_c.so:graphics/geos \
				libexpat.so:textproc/expat2 \
				libsqlite3.so:databases/sqlite3
SPATIAL_LDFLAGS=			-L${LOCALBASE}/lib -lgdal -lproj -lgeos_c -lgeos -lexpat -lsqlite3
DUCKLAKE_LIB_DEPENDS=			libroaring.so:devel/croaring

TPCE_DESC=			Enable building of the TPC-E tool
TPCE_CMAKE_BOOL=		BUILD_TPCE

VSS_CXXFLAGS=			-I${WRKSRC}/extension/vss/src/include # workaround for the header not being found

post-extract:
	# remove the jemalloc extension directory just in case
	@${RM} -r ${WRKSRC}/extension/jemalloc

post-extract-POSTGRES_SCANNER-on: # the git submodule database-connector is not in the GitHub tarball; same commit as for sqlite_scanner
	@${CP} -R ${WRKSRC}/extension/sqlite_scanner/database-connector/. ${WRKSRC}/extension/postgres_scanner/database-connector

post-patch: # remove cmake files of out-of-tree extensions to build them like in-tree extensions (avoid fetching from git)
	@${RM} ${WRKSRC}/.github/config/extensions/*.cmake

post-test: # run tests
	@cd ${TEST_WRKSRC} && test/unittest "test/sql/*" "~*.test_slow"

# tests as of 2.0.1: All tests passed (25 skipped tests, 303052 assertions in 5218 test cases)

.include <bsd.port.mk>
