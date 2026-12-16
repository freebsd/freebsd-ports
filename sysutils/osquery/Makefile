PORTNAME=	osquery
DISTVERSION=	5.24.1
CATEGORIES=	sysutils
MASTER_SITES+=	https://github.com/ocochard/osquery/commit/:patches
DISTFILES+=	1eb360f76232.patch?full_index=1:patches
EXTRACT_ONLY=	${DISTNAME}${EXTRACT_SUFX} \
		ocochard-linenoise-ng-2c90f29_GH0${EXTRACT_SUFX}

PATCH_SITES=	https://github.com/ocochard/osquery/commit/
PATCHFILES=	76fe7ee80d2f.patch?full_index=1:-p1 \
		f50cf066421b.patch?full_index=1:-p1 \
		d4eedb72da3a.patch?full_index=1:-p1 \
		a6ae53ad805a.patch?full_index=1:-p1 \
		177ff5d49241.patch?full_index=1:-p1 \
		29c59acbcf48.patch?full_index=1:-p1 \
		69fa85dc48b5.patch?full_index=1:-p1

MAINTAINER=	olivier@FreeBSD.org
COMMENT=	SQL powered operating system instrumentation and analytics
WWW=		https://osquery.io/

LICENSE=	APACHE20 GPLv2
LICENSE_COMB=	multi
LICENSE_FILE_APACHE20=	${WRKSRC}/LICENSE

ONLY_FOR_ARCHS=	aarch64 amd64
ONLY_FOR_ARCHS_REASON=	osquery upstream only tests on x86_64 and aarch64

BUILD_DEPENDS=	bash:shells/bash \
		${LOCALBASE}/include/rapidjson/document.h:devel/rapidjson \
		${LOCALBASE}/include/gtest/gtest_prod.h:devel/googletest
LIB_DEPENDS=	libaugeas.so:textproc/augeas \
		libxml2.so:textproc/libxml2 \
		liblz4.so:archivers/liblz4 \
		libboost_filesystem.so:devel/boost-libs \
		libgflags.so:devel/gflags \
		libglog.so:devel/glog \
		librocksdb.so:databases/rocksdb \
		libtsk.so:sysutils/sleuthkit \
		libthrift.so:devel/thrift-cpp \
		libyara.so:security/yara \
		libyaml-cpp.so:devel/yaml-cpp \
		libzstd.so:archivers/zstd

USES=		cmake compiler:c++17-lang cpe localbase:ldflags \
		pkgconfig python:build,3.7+ sqlite ssl
USE_RC_SUBR=	osqueryd

CPE_VENDOR=	linuxfoundation

USE_GITHUB=	yes
GH_ACCOUNT=	osquery
GH_TAGNAME=	${DISTVERSION}
GH_TUPLE=	ocochard:linenoise-ng:2c90f29:linenoiseng/libraries/cmake/source/linenoise-ng/src

EXTRA_PATCHES=	${WRKDIR}/1eb360f76232-freebsd.patch:-p1

.include <bsd.port.options.mk>

.if ${OSVERSION} < 1500050
EXTRA_PATCHES+=	${PATCHDIR}/extra-osquery_events_CMakeLists.txt
.endif

CMAKE_OFF=	OSQUERY_BUILD_TESTS \
		OSQUERY_BUILD_BPF \
		OSQUERY_BUILD_DPKG \
		OSQUERY_BUILD_ETW \
		OSQUERY_BUILD_AWS

CMAKE_ARGS=	-DOSQUERY_TOOLCHAIN_SYSROOT= \
		-DOSQUERY_VERSION=${DISTVERSION}

PLIST_FILES=	bin/osqueryd \
		bin/osqueryi

post-extract:
	@${SED} \
		-e '/^diff --git a\/libraries\/cmake\/source\/linenoise-ng\/src/,/^diff --git/{/^diff --git a\/libraries\/cmake\/source\/linenoise-ng\/src/d; /^diff --git/!d;}' \
		'${DISTDIR}/1eb360f76232.patch?full_index=1' \
		> ${WRKDIR}/1eb360f76232-freebsd.patch

.include <bsd.port.mk>
