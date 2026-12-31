PORTNAME=	vector
DISTVERSIONPREFIX=	v
DISTVERSION=	0.63.0
PORTREVISION=	1
CATEGORIES=	sysutils net

MAINTAINER=	vanilla@FreeBSD.org
COMMENT=	High-performance observability data pipeline
WWW=		https://vector.dev \
		https://github.com/vectordotdev/vector

# rustc runs out of address space compiling the 'vector' crate on 32-bit
# targets ("memory allocation of 523776 bytes failed", 144i386-default)
NOT_FOR_ARCHS=	armv6 armv7 i386 powerpc
NOT_FOR_ARCHS_REASON=	the vector crate does not fit in a 32-bit address space when built by rustc

LICENSE=	MPL20
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	bash:shells/bash \
		protoc:devel/protobuf
LIB_DEPENDS=	libonig.so:devel/oniguruma \
		libzstd.so:archivers/zstd

USES=		cargo cmake:indirect gmake perl5 pkgconfig
USE_PERL5=	build
USE_GITHUB=	yes
GH_ACCOUNT=	vectordotdev
USE_RC_SUBR=	vector
BINARY_ALIAS=	git=false

CARGO_FEATURES=	--no-default-features \
		base sources-dnstap tikv-jemallocator

#LTO_UNSAFE=	yes
#CARGO_ENV+=	CARGO_PROFILE_RELEASE_LTO=off \
#		CARGO_PROFILE_RELEASE_CODEGEN_UNITS=8

LDFLAGS+=	-Wl,--undefined-version

PLIST_FILES=	bin/vector \
		"@sample etc/vector/vector.yaml.sample"

post-install:
	${MKDIR} ${STAGEDIR}${ETCDIR}
	${INSTALL_DATA} ${WRKSRC}/config/vector.yaml \
		${STAGEDIR}${PREFIX}/etc/vector/vector.yaml.sample

.include <bsd.port.mk>
