PORTNAME=	sl2tps
PORTVERSION=	0.4.2
PORTREVISION=	3
CATEGORIES=	net
MASTER_SITES=	SF/libpdel/${PORTNAME}/${PORTVERSION}

MAINTAINER=	ports@FreeBSD.org
COMMENT=	Simple L2TP server based on libpdel(3) and netgraph(4)
WWW=		https://sourceforge.net/projects/libpdel/

LICENSE=	BSD3CLAUSE
LICENSE_FILE=	${WRKSRC}/COPYRIGHT

LIB_DEPENDS=	libpdel.so:devel/libpdel \
		libexpat.so:textproc/expat2

USES=		uidfix

post-patch:
	@${REINPLACE_CMD} -e \
		's|$${PREFIX}/include|$${LOCALBASE}/include|g ; \
		 /-g/s|^CFLAGS|#CFLAGS|g ; \
		 s|$${PREFIX}/lib|$${LOCALBASE}/lib|g ; \
		 s|$${PREFIX}/man|$${PREFIX}/share/man|g' ${WRKSRC}/Makefile

.include <bsd.port.mk>
