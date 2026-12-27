PORTNAME=	fuse-zip
PORTVERSION=	0.7.2
CATEGORIES=	filesystems sysutils
MASTER_SITES=	https://bitbucket.org/agalanin/fuse-zip/downloads/

MAINTAINER=	longros@FreeBSD.org
COMMENT=	FUSE filesystem to mount ZIP archives with write support
WWW=		https://bitbucket.org/agalanin/fuse-zip/

LICENSE=	GPLv3+
LICENSE_FILE=	${WRKSRC}/LICENSE

LIB_DEPENDS=	libzip.so:archivers/libzip

USES=		compiler:c++11-lang fuse gmake pkgconfig

MAKE_ARGS=	CXXFLAGS="${CXXFLAGS} -std=c++11"

PLIST_FILES=	bin/${PORTNAME} share/man/man1/${PORTNAME}.1.gz
PORTDOCS=	README.md changelog

OPTIONS_DEFINE=	DOCS

do-install:
	${INSTALL_PROGRAM} ${WRKSRC}/${PORTNAME} ${STAGEDIR}${PREFIX}/bin
	${INSTALL_MAN} ${WRKSRC}/${PORTNAME}.1 ${STAGEDIR}${PREFIX}/share/man/man1

do-install-DOCS-on:
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
	${INSTALL_DATA} ${PORTDOCS:S|^|${WRKSRC}/|} ${STAGEDIR}${DOCSDIR}

.include <bsd.port.mk>
