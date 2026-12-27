PORTNAME=	ola
DISTVERSION=	0.10.9
PORTREVISION=	13
CATEGORIES=	misc
MASTER_SITES=	https://github.com/OpenLightingProject/ola/releases/download/${DISTVERSION}/

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Open Lighting Architecture: framework for lighting control information
WWW=		https://www.openlighting.org/ola/ \
		https://github.com/OpenLightingProject/ola

LICENSE=	GPLv2+

LIB_DEPENDS=	libabsl_base.so:devel/abseil \
		libavahi-common.so:net/avahi-app \
		libftdi1.so:devel/libftdi1 \
		liblo.so:audio/liblo \
		libmicrohttpd.so:www/libmicrohttpd \
		libprotobuf.so:devel/protobuf \
		libuuid.so:misc/libuuid
TEST_DEPENDS=	cppunit>0:devel/cppunit

USES=		bison gmake libtool localbase pkgconfig
USE_LDCONFIG=	yes

# C++17 is required by protobuf 29.x; re-enable C++17-removed features that
# OLA 0.10.x still uses.
CXXFLAGS+=	-std=gnu++17 \
		-D_LIBCPP_ENABLE_CXX17_REMOVED_AUTO_PTR \
		-D_LIBCPP_ENABLE_CXX17_REMOVED_UNARY_BINARY_FUNCTION \
		-D_LIBCPP_ENABLE_CXX17_REMOVED_BINDERS \
		-D_LIBCPP_ENABLE_CXX17_REMOVED_RANDOM_SHUFFLE

GNU_CONFIGURE=	yes

CONFIGURE_ARGS=		--disable-unittests --disable-examples
CONFIGURE_ARGS+=	--disable-fatal-warnings # see https://github.com/OpenLightingProject/ola/issues/1962

TEST_TARGET=	check
INSTALL_TARGET=	install-strip
TESTING_UNSAFE=	1 test fails, see https://github.com/OpenLightingProject/ola/issues/1872

do-test:
	@cd ${WRKSRC} && \
		${SETENV} ${MAKE_ENV} ./configure ${CONFIGURE_ARGS} --enable-unittests && \
		${SETENV} ${MAKE_ENV} ${GMAKE} ${TEST_TARGET}

# tests as of 0.10.9: # TOTAL: 80 # PASS: 79 # SKIP: 0 # XFAIL: 0 # FAIL: 1 # XPASS: 0 # ERROR: 0

.include <bsd.port.mk>
