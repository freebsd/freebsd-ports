PORTNAME=	Compress-LZW
PORTVERSION=	0.04
CATEGORIES=	archivers perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Pure perl implementation of LZW
WWW=		https://metacpan.org/release/Compress-LZW

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual

BUILD_DEPENDS=	${RUN_DEPENDS}
RUN_DEPENDS=	p5-Moo>=1.001000:devel/p5-Moo \
		p5-Type-Tiny>0:devel/p5-Type-Tiny \
		p5-namespace-clean>0:devel/p5-namespace-clean \
		p5-strictures>0:devel/p5-strictures

NO_ARCH=	yes
USES=		perl5
USE_PERL5=	configure

.include <bsd.port.mk>
