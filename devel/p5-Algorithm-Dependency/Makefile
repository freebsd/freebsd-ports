PORTNAME=	Algorithm-Dependency
PORTVERSION=	1.112
CATEGORIES=	devel perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Base class for implementing various dependency trees
WWW=		https://metacpan.org/release/Algorithm-Dependency

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_RUN_DEPENDS=	p5-Params-Util>=0.31:devel/p5-Params-Util
TEST_DEPENDS=		p5-Test-ClassAPI>=0.6:devel/p5-Test-ClassAPI

USES=		perl5
USE_PERL5=	configure

NO_ARCH=	yes

.include <bsd.port.mk>
