PORTNAME=	mold
DISTVERSIONPREFIX=	v
DISTVERSION=	3.1.0
CATEGORIES=	devel

MAINTAINER=	tagattie@FreeBSD.org
COMMENT=	Modern Linker
WWW=		https://github.com/rui314/mold

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

LIB_DEPENDS=	libzstd.so:archivers/zstd
TEST_DEPENDS=	bash:shells/bash \
		gcc${GCC_DEFAULT}:lang/gcc${GCC_DEFAULT} \
		${LOCALBASE}/bin/readelf:devel/binutils

USES=		cargo shebangfix

USE_GITHUB=	yes
GH_ACCOUNT=	rui314

SHEBANG_FILES=	tests/elf/*.sh \
		tests/macho/*.sh

CARGO_INSTALL=	no
CARGO_ENV=	TEST_GCC=${LOCALBASE}/bin/gcc${GCC_DEFAULT} \
		TEST_GXX=${LOCALBASE}/bin/g++${GCC_DEFAULT} \
		ZSTD_SYS_USE_PKG_CONFIG=1

PLIST_FILES=	bin/ld.${PORTNAME} \
		bin/${PORTNAME} \
		libexec/${PORTNAME}/ld \
		share/man/man1/ld.${PORTNAME}.1.gz \
		share/man/man1/${PORTNAME}.1.gz

.include <bsd.port.pre.mk>

.if ${ARCH} == armv7 || ${ARCH} == i386
LIB_DEPENDS+=	libatomic.so:lang/gcc${GCC_DEFAULT}
LDFLAGS+=	-L${LOCALBASE}/lib/gcc${GCC_DEFAULT} -latomic
.endif

do-install:
	@${MKDIR} ${STAGEDIR}${PREFIX}/libexec/${PORTNAME}
	${INSTALL_PROGRAM} ${CARGO_TARGET_DIR}/*/${PORTNAME} \
		${STAGEDIR}${PREFIX}/bin
	${INSTALL_MAN} ${WRKSRC}/docs/${PORTNAME}.1 \
		${STAGEDIR}${PREFIX}/share/man/man1
	${RLN} ${PORTNAME} \
		${STAGEDIR}${PREFIX}/bin/ld.${PORTNAME}
	${RLN} ${STAGEDIR}${PREFIX}/bin/${PORTNAME} \
		${STAGEDIR}${PREFIX}/libexec/${PORTNAME}/ld
	${RLN} ${PORTNAME}.1 \
		${STAGEDIR}${PREFIX}/share/man/man1/ld.${PORTNAME}.1

.include <bsd.port.post.mk>
