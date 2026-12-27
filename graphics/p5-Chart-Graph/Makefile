PORTNAME=	Chart-Graph
PORTVERSION=	3.2
PORTREVISION=	13
CATEGORIES=	graphics perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Perl extension for a front-end to gnuplot, XRT, and Xmgrace
WWW=		https://metacpan.org/release/Chart-Graph

LICENSE=	GPLv2

RUN_DEPENDS=	gnuplot:math/gnuplot \
		ppmtogif:graphics/netpbm \
		xmgrace:math/grace

USES=		perl5
USE_PERL5=	configure

post-patch:
	@${REINPLACE_CMD} -e "s,%%LOCALBASE%%,${LOCALBASE}," ${WRKSRC}/Makefile.PL

.include <bsd.port.mk>
