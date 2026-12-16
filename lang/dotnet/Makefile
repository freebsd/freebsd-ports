PORTNAME=	dotnet
DISTVERSION?=	${DOTNETVERSION}.15
PORTREVISION?=	0
CATEGORIES=	lang devel
MASTER_SITES=	${NO_RELEASE_JSON:Uhttps\://github.com/dotnet/dotnet/releases/download/${GH_TAGNAME}/release.json?dummy=/\:dotnetmanifest} \
		LOCAL/arrowd/dotnet/:bootstrap \
		LOCAL/pkubaj/dotnet/:bootstrap \
		https://github.com/sec/dotnet-core-freebsd-source-build/releases/download/${BOOTSTRAP_SDKVERSION}-vmr/:bootstrap
DISTFILES=	${NO_RELEASE_JSON:Urelease.json-${PORTVERSION}\:dotnetmanifest} \
		${BOOTSTRAP_SOURCEBUILT_ARTIFACTS_DISTNAME}${EXTRACT_SUFX}:bootstrap \
		${BOOTSTRAP_SDK_DISTNAME}${EXTRACT_SUFX}:bootstrap
DIST_SUBDIR=	dotnet
EXTRACT_ONLY=	${DISTNAME}${EXTRACT_SUFX}

MAINTAINER=	arrowd@FreeBSD.org
COMMENT=	Open-source developer platform and a cross-platform runtime for cloud, mobile, desktop, and IoT apps
WWW=		https://dot.net

LICENSE=	MIT

ONLY_FOR_ARCHS?=	aarch64 amd64 powerpc64le

BUILD_DEPENDS=	bash:shells/bash \
		cmake:devel/cmake-core \
		git:devel/git \
		ggrep:textproc/gnugrep \
		terminfo-db>0:misc/terminfo-db \
		${LOCALBASE}/lib/compat/libssl.so.111:misc/compat13x
LIB_DEPENDS?=	libbrotlienc.so:archivers/brotli \
		libicuuc.so:devel/icu \
		libinotify.so:devel/libinotify \
		libunwind.so.11:devel/libunwind-devel
RUN_DEPENDS=	terminfo-db>0:misc/terminfo-db \
		dotnet:lang/dotnet-host

USES=		autoreconf:build gssapi:mit llvm:noexport pkgconfig \
		python:build,3.9+ shebangfix ssl

USE_GITHUB=	yes
GH_TAGNAME?=	v${SDKVERSION}

SHEBANG_FILES+=	src/diagnostics/src/Tools/dotnet-trace/*.sh

BINARY_ALIAS=	grep=${LOCALBASE}/bin/ggrep
DOTNET_ENV+=	PYTHON=${PYTHON_CMD}

# devel/libunwind-devel keeps its development files outside of the default
# paths so that it can be installed alongside devel/libunwind.  CPATH is used
# for the headers because the build overrides the compiler flags.
DOTNET_ENV+=	CMAKE_LIBRARY_PATH=${LOCALBASE}/libunwind11/lib \
		CMAKE_INCLUDE_PATH=${LOCALBASE}/libunwind11/include \
		CPATH=${LOCALBASE}/libunwind11/include

BOOTSTRAP_DOTNETVERSION?=			10.0
BOOTSTRAP_SDKVERSION?=				${BOOTSTRAP_DOTNETVERSION}.115
BOOTSTRAP_SDKVERSIONSUFFIX?=			-servicing.26529.108
BOOTSTRAP_SOURCEBUILT_ARTIFACTS_DISTNAME?=	Private.SourceBuilt.Artifacts.${BOOTSTRAP_SDKVERSION}${BOOTSTRAP_SDKVERSIONSUFFIX}.freebsd-${DOTNET_ARCH}
BOOTSTRAP_SDK_DISTNAME=				dotnet-sdk-${BOOTSTRAP_SDKVERSION}-freebsd-${DOTNET_ARCH}

DOTNETVERSION?=		10.0
SDKVERSION?=		${DOTNETVERSION}.115
SDKVERSIONSUFFIX?=	-servicing.26529.108
SDKSERVICESUFFIX?=	-servicing.26529.108
MANIFESTSUFFIX=		${DOTNETVERSION}.100
DOTNET_ARCH=		${ARCH:S|amd64|x64|:C|aarch64|arm64|:S|powerpc64le|ppc64le|}
SDK_DISTNAME?=		dotnet-sdk-${SDKVERSION}-${SDK_RID}
SDK_RID?=		freebsd.${_OSVERSION_MAJOR}-${DOTNET_ARCH}
DOTNET_BUILD_SH_EXTRA_FLAGS?=	--source-build
.ifndef NO_RELEASE_JSON
DOTNET_BUILD_SH_SOURCELINK_FLAG=	--release-manifest release.json
.else
DOTNET_BUILD_SH_SOURCELINK_FLAG=	--source-repository https://github.com/dotnet/dotnet \
					--source-version ${GH_TAGNAME}
.endif

ARTIFACTS_SUBDIR?=	/artifacts/assets/Release
SOURCEBUILT_ARTIFACTS_DISTNAME?=Private.SourceBuilt.Artifacts.${SDKVERSION}${SDKSERVICESUFFIX}.freebsd-${DOTNET_ARCH}

PLIST_SUB=	DOTNET_ARCH=${DOTNET_ARCH} FULL_DOTNETVERSION=${DISTVERSION} \
		DOTNETVERSION=${DOTNETVERSION} SDKVERSION=${SDKVERSION} \
		SDK_RID=${SDK_RID} SDKVERSIONSUFFIX=${SDKVERSIONSUFFIX} \
		MANIFESTSUFFIX=${MANIFESTSUFFIX}

.if defined(DOTNET_PORTABLE)
SDK_RID=		freebsd-${DOTNET_ARCH}
PORTABLE_BUILD_FLAG=	/p:PortableBuild=true
PLIST_SUB+=	NONPORTABLE="@comment "
.else
PLIST_SUB+=	NONPORTABLE=
.endif

.include <bsd.port.pre.mk>

.if ${DOTNETVERSION:R} == 8 && ${ARCH} == aarch64
BROKEN=		"crossgen2" exited with code 139
.endif

.if ${SSL_DEFAULT} == base && ${DOTNETVERSION:R} > 8
EXTRA_PATCHES=	${PATCHDIR}/extra-patch-base-openssl
.endif

.if ${ARCH} == amd64
PLIST_SUB+=	VXSORT=
.else
PLIST_SUB+=	VXSORT="@comment "
.endif

.if ${ARCH} == powerpc64le
DOTNET_BUILD_SH_EXTRA_FLAGS+=	--use-mono-runtime /p:SkipDetectBinaries=true
PLIST_SUB+=	CORECLR="@comment " MONO=
.else
PLIST_SUB+=	CORECLR= MONO="@comment "
.endif

post-extract:
.ifndef NO_RELEASE_JSON
	${CP} ${DISTDIR}/${DIST_SUBDIR}/release.json-${PORTVERSION} ${WRKSRC}/release.json
.endif

	@${MKDIR} ${WRKDIR}/packages
	${EXTRACT_CMD} ${EXTRACT_BEFORE_ARGS} \
		${DISTDIR}/${DIST_SUBDIR}/${BOOTSTRAP_SOURCEBUILT_ARTIFACTS_DISTNAME}${EXTRACT_SUFX} \
		-C ${WRKDIR}/packages \
		${EXTRACT_AFTER_ARGS}

	@${MKDIR} ${WRKDIR}/bootstrap_sdk
	${EXTRACT_CMD} ${EXTRACT_BEFORE_ARGS} \
		${DISTDIR}/${DIST_SUBDIR}/${BOOTSTRAP_SDK_DISTNAME}${EXTRACT_SUFX} \
		-C ${WRKDIR}/bootstrap_sdk \
		${EXTRACT_AFTER_ARGS}

	${ELFCTL} -e +noaslr ${WRKDIR}/bootstrap_sdk/dotnet

pre-configure:
	${FIND} ${WRKSRC} -path '*/eng/common/native/init-os-and-arch.sh' -exec \
		${REINPLACE_CMD} -e 's,CPUName=$$(uname -m),CPUName=$$(uname -p),' \
		-e 's,^    ppc64le),    ppc64le|powerpc64le),' {} +

do-build:
	cd ${WRKSRC} && ${SETENV} ${MAKE_ENV} ${DOTNET_ENV} ./build.sh \
		${DOTNET_BUILD_SH_SOURCELINK_FLAG} \
		--clean-while-building \
		--with-sdk ${WRKDIR}/bootstrap_sdk \
		--with-packages ${WRKDIR}/packages \
		${DOTNET_BUILD_SH_EXTRA_FLAGS} \
		-- \
		/p:MinimalConsoleLogOutput=false \
		-maxcpucount:${MAKE_JOBS_NUMBER} \
		${PORTABLE_BUILD_FLAG}

do-install:
	@${MKDIR} ${STAGEDIR}${DATADIR}
	${EXTRACT_CMD} ${EXTRACT_BEFORE_ARGS} ${WRKSRC}${ARTIFACTS_SUBDIR}/${SDK_DISTNAME}${EXTRACT_SUFX} -C ${STAGEDIR}${DATADIR} ${EXTRACT_AFTER_ARGS}
.if ${DOTNETVERSION:R} == 8
	${RM} -r ${STAGEDIR}${DATADIR}/packs/NETStandard.Library.Ref
.else
	@${MKDIR} ${STAGEDIR}${DATADIR}/library-packs
	${FIND} ${WRKSRC}/artifacts/packages/Release -name "*freebsd*.nupkg" -exec \
		${INSTALL_DATA} {} ${STAGEDIR}${DATADIR}/library-packs/ \;
.endif

	${STRIP_CMD} ${STAGEDIR}${DATADIR}/sdk/${SDKVERSION}/AppHostTemplate/apphost
	${STRIP_CMD} ${STAGEDIR}${DATADIR}/packs/Microsoft.NETCore.App.Host.${SDK_RID}/${DISTVERSION}/runtimes/${SDK_RID}/native/apphost
.if ${ARCH} != powerpc64le
	${STRIP_CMD} ${STAGEDIR}${DATADIR}/packs/Microsoft.NETCore.App.Host.${SDK_RID}/${DISTVERSION}/runtimes/${SDK_RID}/native/singlefilehost
.endif
.if ${DOTNETVERSION:R} > 8 && ${ARCH} != powerpc64le
	${STRIP_CMD} ${STAGEDIR}${DATADIR}/packs/runtime.${SDK_RID}.Microsoft.DotNet.ILCompiler/${DISTVERSION}/tools/ilc
.endif
	${FIND} ${STAGEDIR}${DATADIR} -name "*.so" -exec ${STRIP_CMD} -s "{}" ";"

bootstrap-makesum:
	cd ${WRKSRC}${ARTIFACTS_SUBDIR} && sha256 ${SOURCEBUILT_ARTIFACTS_DISTNAME}${EXTRACT_SUFX}
	@${ECHO_CMD} -n "SIZE (${DIST_SUBDIR}/${SOURCEBUILT_ARTIFACTS_DISTNAME}${EXTRACT_SUFX}) = "
	@${STAT} -f %z ${WRKSRC}${ARTIFACTS_SUBDIR}/${SOURCEBUILT_ARTIFACTS_DISTNAME}${EXTRACT_SUFX}

	@cd ${WRKSRC}${ARTIFACTS_SUBDIR} && sha256 ${SDK_DISTNAME}${EXTRACT_SUFX}
	@${ECHO_CMD} -n "SIZE (${DIST_SUBDIR}/${SDK_DISTNAME}${EXTRACT_SUFX}) = "
	@${STAT} -f %z ${WRKSRC}${ARTIFACTS_SUBDIR}/${SDK_DISTNAME}${EXTRACT_SUFX}

	@${ECHO_CMD}

.include <bsd.port.post.mk>
