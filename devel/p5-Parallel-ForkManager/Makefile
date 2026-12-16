PORTNAME=	Parallel-ForkManager
PORTVERSION=	2.04
CATEGORIES=	devel perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Simple parallel processing fork manager
WWW=		https://metacpan.org/release/Parallel-ForkManager

LICENSE=	ART10 GPLv1+
LICENSE_COMB=	dual

BUILD_DEPENDS=	${RUN_DEPENDS}
RUN_DEPENDS=	p5-Moo>=0:devel/p5-Moo
TEST_DEPENDS=	p5-Test-Warn>=0:devel/p5-Test-Warn

USES=		cpe perl5
CPE_VENDOR=	cpan
CPE_PRODUCT=	${PORTNAME:tl:S/-/\\:\\:/g}
USE_PERL5=	configure

NO_ARCH=	yes

.include <bsd.port.mk>
