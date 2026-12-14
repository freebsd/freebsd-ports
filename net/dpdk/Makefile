PORTNAME=	dpdk
DISTVERSION=	26.11.0
CATEGORIES=	net
MASTER_SITES=	http://fast.dpdk.org/rel/
#PKGNAMESUFFIX=	${PORTVERSION:R}
DISTNAME=	${PORTNAME}-${DISTVERSION:R}

MAINTAINER=	fluffy@FreeBSD.org
COMMENT=	DPDK: Software libraries for packet processing
WWW=		https://dpdk.org/

LICENSE=	BSD3CLAUSE
LICENSE_FILE=	${WRKSRC}/license/README

ONLY_FOR_ARCHS=	aarch64 amd64 powerpc64le
ONLY_FOR_ARCHS_REASON=	only supported on aarch64, amd64, and powerpc64le

BUILD_DEPENDS=	objdump:devel/binutils \
		${PYTHON_PKGNAMEPREFIX}pyelftools>0:devel/py-pyelftools@${PY_FLAVOR}

LIB_DEPENDS=	libelf.so.1:devel/elfutils \
		libjansson.so:devel/jansson \
		libpcap.so.1:net/libpcap \
		libisal.so:devel/isa-l
LIB_DEPENDS+=	${LIB_DEPENDS_${ARCH}}
LIB_DEPENDS_amd64=	libIPSec_MB.so:security/intel-ipsec-mb

USES=		cpe kmod meson libarchive localbase:ldflags pkgconfig:both \
		python shebangfix ssl tar:xz
USE_LDCONFIG=	yes
CPE_VENDOR=	dpdk
CPE_PRODUCT=	data_plane_development_kit
LDFLAGS+=	-Wl,--undefined-version
SHEBANG_GLOB=	*.py *.sh
BINARY_ALIAS=	python3=${PYTHON_CMD}

CONFLICTS_INSTALL=	dpdk2[024].11

# Limit to LTS releases only
PORTSCOUT=	limit:^${PORTVERSION:R}

.if defined(CPUTYPE)
DPDK_CPUTYPE=${CPUTYPE}
.else
DPDK_CPUTYPE=default
.endif

MESON_ARGS=	-Ddefault_library=shared \
		-Denable_driver_sdk=true \
		-Dc_link_args=-Wl,--undefined-version \
		-Dmachine=${DPDK_CPUTYPE}

#WRKSRC=		${WRKDIR}/${PORTNAME}-stable-${DISTVERSION}

OPTIONS_DEFINE=		DOCS EXAMPLES TEST TOOLS
OPTIONS_DEFAULT=	TOOLS
OPTIONS_SUB=		yes

TEST_DESC=		Build and install automated unit test binary
TOOLS_DESC=		Install tool scripts

DOCS_MESON_TRUE=	enable_docs
DOCS_BUILD_DEPENDS=	doxygen:devel/doxygen \
			sphinx-build-${PYTHON_VER}:textproc/py-sphinx@${PY_FLAVOR}\
			${PYTHON_PKGNAMEPREFIX}sphinx_rtd_theme>=0:textproc/py-sphinx_rtd_theme@${PY_FLAVOR}
DOCS_BINARY_ALIAS=	sphinx-build=sphinx-build-${PYTHON_VER}
DOCS_PORTDOCS=		*

EXAMPLES_MESON_ON=	-Dexamples=all
EXAMPLES_MESON_OFF=	-Dexamples=''

TEST_MESON_TRUE=	tests

TOOLS_RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}pyelftools>=0:devel/py-pyelftools@${PY_FLAVOR}

PLIST_SUB+=	LIBMAJOR=27 LIBVER=27.0

.include <bsd.port.options.mk>

# powerpc64le: platform=native uses getauxval(AT_PLATFORM) which does not
# exist on FreeBSD; use generic (power8 baseline) unless the user set CPUTYPE.
.if ${ARCH} == "powerpc64le"
.  if defined(CPUTYPE)
MESON_ARGS+=	-Dplatform=${CPUTYPE}
.  else
MESON_ARGS+=	-Dplatform=generic
.  endif
PLIST_SUB+=	AARCH64="@comment " \
		AMD64="@comment " \
		POWERPC64LE="" \
		NOTPOWERPC64LE="@comment "
.elif ${ARCH} == "aarch64"
PLIST_SUB+=	AARCH64="" \
		AMD64="@comment " \
		POWERPC64LE="@comment " \
		NOTPOWERPC64LE=""
.elif ${ARCH} == "amd64"
PLIST_SUB+=	AARCH64="@comment " \
		AMD64="" \
		POWERPC64LE="@comment " \
		NOTPOWERPC64LE=""
.endif

post-patch-TOOLS-off:
	# do not build tools
	@${REINPLACE_CMD} -e "/^subdir('usertools')/d" \
		${WRKSRC}/meson.build

.include <bsd.port.mk>
