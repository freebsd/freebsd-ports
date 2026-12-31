PORTNAME=	POE-Component-EasyDBI
PORTVERSION=	1.30
CATEGORIES=	databases perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	POE Component for simplified DBI usage
WWW=		https://metacpan.org/release/POE-Component-EasyDBI

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_RUN_DEPENDS=	p5-DBI>=1.38:databases/p5-DBI \
			p5-Params-Util>=0:devel/p5-Params-Util \
			p5-POE>=0.3101:devel/p5-POE \
			p5-Try-Tiny>=0:lang/p5-Try-Tiny
TEST_DEPENDS=		p5-Test-Requires>=0.08:devel/p5-Test-Requires

USES=		perl5
USE_PERL5=	modbuildtiny

NO_ARCH=	yes

.include <bsd.port.mk>
