PORTNAME=	sccache
DISTVERSIONPREFIX=	v
DISTVERSION=	0.11.0
PORTREVISION=	1
PORTEPOCH=	1
CATEGORIES=	devel

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	Like ccache with cloud storage support
WWW=		https://github.com/mozilla/sccache

LICENSE=	Apache-2.0 MPL-2.0 OpenSSL
LICENSE_COMB=	multi
LICENSE_FILE_Apache-2.0=	${WRKSRC}/LICENSE
LICENSE_FILE_MPL-2.0=	${CARGO_VENDOR_DIR}/option-ext-0.2.0/LICENSE.txt
LICENSE_FILE_OpenSSL=	${CARGO_VENDOR_DIR}/ring-0.17.13/LICENSE

ONLY_FOR_ARCHS=	aarch64 amd64 i386 powerpc64 powerpc64le
ONLY_FOR_ARCHS_REASON=	ring crate not ported to other architectures

USES=		cargo ssl

LIB_DEPENDS+=	libzstd.so:archivers/zstd

USE_GITHUB=	yes
GH_ACCOUNT=	mozilla

OPTIONS_DEFINE=		DOCS
OPTIONS_DEFAULT=	DOCS

PLIST_FILES=	bin/sccache \
		bin/sccache-dist
PORTDOCS=	*
SUB_FILES=	pkg-message

CARGO_FEATURES=	dist-client,dist-server

do-install-DOCS-on:
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
	${INSTALL_DATA} ${WRKSRC}/README.md ${STAGEDIR}${DOCSDIR}
	cd ${WRKSRC}/docs && ${COPYTREE_SHARE} . ${STAGEDIR}${DOCSDIR}

.include <bsd.port.mk>
