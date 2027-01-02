PORTNAME=	Number-WithError-LaTeX
DISTVERSION=	0.10
CATEGORIES=	math perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:SMUELLER
PKGNAMEPREFIX=	p5-

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	LaTeX output for Number::WithError
WWW=		https://metacpan.org/release/Number-WithError-LaTeX

LICENSE=	Artistic-1.0-Perl GPL-1.0-or-later
LICENSE_COMB=	dual

BUILD_DEPENDS=	${RUN_DEPENDS}
RUN_DEPENDS=	p5-Params-Util>=0:devel/p5-Params-Util \
		p5-prefork>=0:devel/p5-prefork \
		p5-Number-WithError>=0:math/p5-Number-WithError \
		p5-TeX-Encode>=0:textproc/p5-TeX-Encode
TEST_DEPENDS=	p5-Test-LectroTest>=0:devel/p5-Test-LectroTest

USES=		perl5
USE_PERL5=	configure

.include <bsd.port.mk>
