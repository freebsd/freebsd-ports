PORTNAME=	gc
DISTVERSION=	8.2.10
PORTREVISION=	2
CATEGORIES=	devel
MASTER_SITES=	https://www.hboehm.info/gc/gc_source/ \
		https://github.com/bdwgc/bdwgc/releases/download/v${PORTVERSION}/
PKGNAMEPREFIX=	boehm-

MAINTAINER=	mce@FreeBSD.org
COMMENT=	Garbage collection and memory leak detection for C and C++
WWW=		https://www.hboehm.info/gc/

LICENSE=	BDWGC
LICENSE_NAME=	Boehm-Demers-Weiser Garbage Collector License
LICENSE_TEXT=	License can be found at http://www.hboehm.info/gc/license.txt
LICENSE_PERMS=	dist-mirror dist-sell pkg-mirror pkg-sell auto-accept

BUILD_DEPENDS=	${LOCALBASE}/lib/libatomic_ops.a:devel/libatomic_ops

USES=		cpe libtool pathfix pkgconfig
CPE_VENDOR=	bdwgc_project
CPE_PRODUCT=	bdwgc
USE_LDCONFIG=	yes

GNU_CONFIGURE=	yes
# NOTE: do not --disable-static, static is useful for e.g. lang/crystal
CONFIGURE_ARGS=	--disable-redirect-malloc \
		--enable-cplusplus \
		--enable-mmap \
		--enable-static

MAKE_JOBS_UNSAFE=	yes
TEST_TARGET=	check

OPTIONS_DEFINE=	DEBUG
DEBUG_CONFIGURE_WITH=	--enable-gc-debug

.ifndef GC_VARIANT
CONFIGURE_ARGS+=	--disable-threads
INSTALL_TARGET=		install-strip
OPTIONS_DEFINE+=	DOCS
DOCS_EXTRA_PATCHES=	${PATCHDIR}/extra-patch-doc_gc.man
PORTDOCS=		*

post-patch-DOCS-on:
	@${REINPLACE_CMD} -e "s,%%PREFIX%%,${PREFIX},g" ${WRKSRC}/doc/gc.man

post-install-DOCS-on:
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
	(cd ${WRKSRC}/doc && ${COPYTREE_SHARE} . ${STAGEDIR}${DOCSDIR} \
		"! -name gc.man.bak -and ! -name gc.man.orig")
.else
PKGNAMESUFFIX=	-${GC_VARIANT}
RUN_DEPENDS+=		${LOCALBASE}/include/gc/gc.h:devel/boehm-gc
USES+=			compiler:c11
CONFIGURE_ARGS+=	--enable-threads=posix
INSTALL_TARGET=		install-exec install-pkgconfigDATA
EXTRA_PATCHES=		${PATCHDIR}/extra-patch-bdw-gc.pc.in
PLIST=			${MASTERDIR}/pkg-plist.threaded
OPTIONS_DEFINE+=	PARALLEL_MARK
PARALLEL_MARK_DESC=	Parallel-thread marking (faster for SMP)
PARALLEL_MARK_CONFIGURE_WITH=	--enable-parallel-mark

post-patch:
	@${REINPLACE_CMD} -e \
		's,libcord\.la,libcord-threaded.la,g ; \
		s,libgc\.la,libgc-threaded.la,g ; \
		s,libgccpp\.la,libgccpp-threaded.la,g ; \
		s,libgctba\.la,libgctba-threaded.la,g' \
		${WRKSRC}/Makefile.in

post-install:
	@${MKDIR} ${STAGEDIR}${PREFIX}/include/gc
	${INSTALL_DATA} ${WRKSRC}/include/gc_pthread_redirects.h \
		${STAGEDIR}${PREFIX}/include/gc
	${MV} ${STAGEDIR}${PREFIX}/libdata/pkgconfig/bdw-gc.pc \
		${STAGEDIR}${PREFIX}/libdata/pkgconfig/bdw-gc-threaded.pc
	@${STRIP_CMD} ${STAGEDIR}${PREFIX}/lib/libcord-threaded.so.1.5.1 \
		${STAGEDIR}${PREFIX}/lib/libgc-threaded.so.1.5.5 \
		${STAGEDIR}${PREFIX}/lib/libgccpp-threaded.so.1.5.0 \
		${STAGEDIR}${PREFIX}/lib/libgctba-threaded.so.1.5.0
.endif

.include <bsd.port.mk>
