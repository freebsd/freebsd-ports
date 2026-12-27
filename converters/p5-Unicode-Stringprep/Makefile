PORTNAME=	Unicode-Stringprep
PORTVERSION=	1.105
PORTREVISION=	1
CATEGORIES=	converters perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Preparation of Internationalized Strings (RFC 3454)
WWW=		https://metacpan.org/release/Unicode-Stringprep

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual

BUILD_RUN_DEPENDS=	p5-Unicode-Normalize>=1:textproc/p5-Unicode-Normalize
TEST_DEPENDS=		p5-Test-NoWarnings>=0:devel/p5-Test-NoWarnings \
			p5-Test-Pod-Coverage>=0:devel/p5-Test-Pod-Coverage \
			p5-Test-Pod>=1:devel/p5-Test-Pod

USES=		perl5
USE_PERL5=	configure

NO_ARCH=	yes

.include <bsd.port.mk>
