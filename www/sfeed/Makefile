PORTNAME=	sfeed
PORTVERSION=	2.4
CATEGORIES=	www
MASTER_SITES=	https://codemadness.org/releases/sfeed/

MAINTAINER=	sunpoet@FreeBSD.org
COMMENT=	RSS and Atom parser
WWW=		https://codemadness.org/sfeed-simple-feed-parser.html \
		https://git.codemadness.org/sfeed/

LICENSE=	ISCL
LICENSE_FILE=	${WRKSRC}/LICENSE

CFLAGS+=	-D__BSD_VISIBLE
MAKE_ARGS=	MANPREFIX=${PREFIX}/share/man \
		STRIP="${STRIP_CMD}"

OPTIONS_DEFINE=	DOCS

.include <bsd.port.mk>
