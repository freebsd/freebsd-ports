PORTNAME=	opennurbs
PORTVERSION=	9.1.26314.09001
DISTVERSIONPREFIX=	v
PORTREVISION=	1
PORTEPOCH=	1
CATEGORIES=	graphics

MAINTAINER=	fernape@FreeBSD.org
COMMENT=	Tools to accurately transfer 3-D geometry between applications
WWW=		http://opennurbs.org/

LICENSE=	ZLIB
LICENSE_FILE=	${WRKSRC}/LICENSE

BROKEN_aarch64	= error: non-const lvalue reference to type '__builtin_va_list' cannot bind to a value of unrelated type 'va_list' (aka 'std::__va_list')
BROKEN_i386	= error: constructor cannot be redeclared

LIB_DEPENDS=	libuuid.so:misc/libuuid

USES=		cmake compiler:c++17-lang iconv:build localbase

USE_GITHUB=	yes
GH_ACCOUNT=	mcneel

USE_LDCONFIG=	yes

CFLAGS+=	-DON_COMPILER_CLANG	\
		-DON_SIZEOF_WCHAR_T=4

OPTIONS_DEFINE=	EXAMPLES

OPTIONS_SINGLE=		LIBTYPE
OPTIONS_SINGLE_LIBTYPE=	SHARED STATIC
OPTIONS_DEFAULT=	SHARED

SHARED_DESC=		Build shared library (.so)
STATIC_DESC=		Build static library (.a)

OPTIONS_SUB=	yes

STATIC_CMAKE_BOOL=	OPENNURBS_BUILD_STATIC

.include <bsd.port.pre.mk>

do-install-EXAMPLES-on:
	@${MKDIR} ${STAGEDIR}${EXAMPLESDIR}
	${INSTALL_DATA} ${WRKSRC}/examples_linking_pragmas.h \
		${STAGEDIR}${EXAMPLESDIR}
	${INSTALL_DATA} ${WRKSRC}/opennurbs.h ${STAGEDIR}${EXAMPLESDIR}
.for i in brep convert gl read roundtrip test userdata write
	@${MKDIR} ${STAGEDIR}${EXAMPLESDIR}/example_${i}
	cd ${WRKSRC}/example_${i} && ${COPYTREE_SHARE} . ${STAGEDIR}${EXAMPLESDIR}/example_${i} "-name *\.cpp -or -name *\.h"
.endfor

post-install-SHARED-on:
	${INSTALL_DATA} ${WRKSRC}/opennurbs_cpp_base.h ${STAGEDIR}${PREFIX}/include/OpenNURBS/
	${MV} ${STAGEDIR}${PREFIX}/lib/libOpenNURBS.so ${STAGEDIR}${PREFIX}/lib/libOpenNURBS.so.0
	${LN} -sf libOpenNURBS.so.0 ${STAGEDIR}${PREFIX}/lib/libOpenNURBS.so
	${RM} ${STAGEDIR}${PREFIX}/lib/*.a

.include <bsd.port.post.mk>
