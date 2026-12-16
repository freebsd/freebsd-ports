PORTNAME=	dps8m
DISTVERSIONPREFIX=	r
DISTVERSION=	3.2.0
CATEGORIES=	emulators
MASTER_SITES=	https://${PORTNAME}.gitlab.io/${PORTNAME}-${DISTVERSIONFULL}-archive/${DISTVERSIONFULL:tu}/ \
		https://${PORTNAME}.gitlab.io/${PORTNAME}-${DISTVERSIONFULL}-archive/${DISTVERSIONFULL:tu}/omnibus/:docs
DISTFILES=	${PORTNAME}-${DISTVERSIONFULL}-src${EXTRACT_SUFX} \
		${_DOC_FILES:S/$/:docs/}
DIST_SUBDIR=	${PORTNAME}-${DISTVERSIONFULL}
EXTRACT_ONLY=	${PORTNAME}-${DISTVERSIONFULL}-src${EXTRACT_SUFX}

MAINTAINER=	alven@FreeBSD.org
COMMENT=	Simulator of the 36-bit GE/Honeywell/Bull 600/6000-series mainframes
WWW=		https://dps8m.gitlab.io/dps8m/ \
		https://gitlab.com/dps8m/dps8m/ \
		https://multics-wiki.swenson.org/index.php/Main_Page

LICENSE=	ICU Multics
LICENSE_COMB=	multi
LICENSE_FILE=	${WRKSRC}/LICENSE.md

ONLY_FOR_ARCHS=	aarch64 amd64 powerpc64 powerpc64le riscv64
ONLY_FOR_ARCHS_REASON=	__uint128_t is only implemented on 64-bit platforms

LIB_DEPENDS=	libuv.so:devel/libuv

USES=		gmake tar:lz

MAKEFILE=	GNUmakefile
MAKE_ARGS=	NO_LTO=1 V=1

CFLAGS_powerpc64=	-Datomic_testandset_64=atomic_testandset_long
CFLAGS_powerpc64le=	-Datomic_testandset_64=atomic_testandset_long
CFLAGS_riscv64=		-Datomic_testandset_64=atomic_testandset_long

WRKSRC=		${WRKDIR}/dps8

OPTIONS_DEFINE=	DOCS

_DOC_FILES=	dps8m-omnibus.pdf

do-install:
.for f in dps8 prt2pdf punutil
	${INSTALL_PROGRAM} ${WRKSRC}/src/${f}/${f} ${STAGEDIR}${PREFIX}/bin
.endfor

post-install-DOCS-on:
	${MKDIR} ${STAGEDIR}${DOCSDIR}
	cd ${DISTDIR}/${DIST_SUBDIR} && ${INSTALL_DATA} ${_DOC_FILES} ${STAGEDIR}${DOCSDIR}

.include <bsd.port.mk>
