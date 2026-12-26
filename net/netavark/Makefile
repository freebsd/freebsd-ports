PORTNAME=	netavark
DISTVERSIONPREFIX=	v
DISTVERSION=	2.0.0-221
DISTVERSIONSUFFIX=	-gdc98c311
CATEGORIES=	net

MAINTAINER=	ahze@FreeBSD.org
COMMENT=	Container network stack for podman
WWW=		https://github.com/containers/netavark

LICENSE=	Apache-2.0
LICENSE_FILE=	${WRKSRC}/LICENSE

IGNORE_FreeBSD_14=	requires pf(4) and libpfctl APIs added in FreeBSD 15.0

BUILD_DEPENDS=	go-md2man:textproc/go-md2man \
		protoc:devel/protobuf
LIB_DEPENDS=	libpfctl.so:net/libpfctl
RUN_DEPENDS=	aardvark-dns:dns/aardvark-dns

USES=		cargo cpe llvm:build,noexport
CPE_VENDOR=	containers
USE_GITHUB=	yes
GH_ACCOUNT=	ahze
USE_RC_SUBR=	netavark_dhcp_proxy

SUB_FILES=	netavark-migrate pkg-message

MAKE_ENV=	LIBCLANG_PATH=${LLVM_PREFIX}/lib

CARGO_BUILD_ARGS=	--bin netavark
CARGO_INSTALL=	no

PLIST_FILES=	libexec/podman/netavark \
		sbin/netavark-migrate \
		share/man/man1/netavark.1.gz \
		share/man/man7/netavark-pf.7.gz
PLIST_DIRS=	libexec/netavark

post-build:
.for page in netavark.1 netavark-pf.7
	go-md2man -in ${WRKSRC}/docs/${page}.md -out ${WRKSRC}/docs/${page}
.endfor

do-install:
	${MKDIR} ${STAGEDIR}${PREFIX}/libexec/podman \
		${STAGEDIR}${PREFIX}/libexec/netavark \
		${STAGEDIR}${PREFIX}/sbin
	${INSTALL_PROGRAM} ${CARGO_TARGET_DIR}/${CARGO_BUILD_TARGET}/release/netavark \
		${STAGEDIR}${PREFIX}/libexec/podman
	${INSTALL_SCRIPT} ${WRKDIR}/netavark-migrate \
		${STAGEDIR}${PREFIX}/sbin/netavark-migrate
	${INSTALL_MAN} ${WRKSRC}/docs/netavark.1 ${STAGEDIR}${PREFIX}/share/man/man1
	${INSTALL_MAN} ${WRKSRC}/docs/netavark-pf.7 ${STAGEDIR}${PREFIX}/share/man/man7

.include <bsd.port.mk>
