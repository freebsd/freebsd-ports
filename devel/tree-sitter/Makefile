PORTNAME=	tree-sitter
DISTVERSIONPREFIX=	v
DISTVERSION=	0.27.2
PORTREVISION=	1
CATEGORIES=	devel

MAINTAINER=	adamw@FreeBSD.org
COMMENT=	Incremental parser generator
WWW=		https://tree-sitter.github.io/tree-sitter/

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		cmake
USE_GITHUB=	yes
USE_LDCONFIG=	yes

PLIST_FILES=	include/tree_sitter/api.h \
		lib/libtree-sitter.so \
		lib/libtree-sitter.so.0.27 \
		libdata/pkgconfig/tree-sitter.pc

.include <bsd.port.mk>
