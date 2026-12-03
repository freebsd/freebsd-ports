PORTNAME=	CppCommon
PORTVERSION=	1.0.6.0
CATEGORIES=	devel

MAINTAINER=	thierry@FreeBSD.org
COMMENT=	Cross-platform C++ common library
WWW=		https://github.com/chronoxor/CppCommon

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	catch2>0:devel/catch2
LIB_DEPENDS=	libfmt.so:devel/libfmt		\
		libuuid.so:misc/libuuid		\
		libsysinfo.so:devel/libsysinfo
TEST_DEPENDS=	catch2>0:devel/catch2

USES=		cmake localbase:ldflags pkgconfig
CMAKE_ON=	CPPCOMMON_SYSTEM_DEPENDENCIES

USE_GITHUB=	yes
GH_ACCOUNT=	chronoxor

LDFLAGS+=	-lexecinfo
USE_LDCONFIG=	yes

OPTIONS_DEFINE=	EXAMPLES
PORTEXAMPLES=	*

do-install-EXAMPLES-on:
	(cd ${WRKSRC}/examples && ${COPYTREE_SHARE} . ${STAGEDIR}${EXAMPLESDIR})

post-install:
	${MV} ${STAGEDIR}${PREFIX}/lib/libcppcommon.so	\
		${STAGEDIR}${PREFIX}/lib/libcppcommon.so.0
	${RLN} libcppcommon.so.0 ${STAGEDIR}${PREFIX}/lib/libcppcommon.so

do-test:
	(cd ${TEST_WRKSRC} && ${TEST_ENV} ./cppcommon-tests)

.include <bsd.port.mk>
