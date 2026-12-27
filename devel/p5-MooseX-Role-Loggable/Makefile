PORTNAME=	MooseX-Role-Loggable
PORTVERSION=	0.114
CATEGORIES=	devel perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Extensive, yet simple, logging role using Log::Dispatchouli
WWW=		https://metacpan.org/release/MooseX-Role-Loggable

LICENSE=	ART10 GPLv1+
LICENSE_COMB=	dual
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_RUN_DEPENDS=	p5-Log-Dispatchouli>=0:devel/p5-Log-Dispatchouli \
			p5-Moo>=1.000001:devel/p5-Moo \
			p5-MooX-Types-MooseLike>=0:devel/p5-MooX-Types-MooseLike \
			p5-namespace-autoclean>=0:devel/p5-namespace-autoclean \
			p5-Safe-Isa>=0:devel/p5-Safe-Isa
TEST_DEPENDS=		p5-Test-Fatal>=0:devel/p5-Test-Fatal

NO_ARCH=	yes
USES=		perl5
USE_PERL5=	configure

.include <bsd.port.mk>
