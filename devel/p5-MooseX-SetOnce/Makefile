PORTNAME=	MooseX-SetOnce
PORTVERSION=	0.202000
CATEGORIES=	devel perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:RJBS
PKGNAMEPREFIX=	p5-
DISTNAME=	${PORTNAME}-${PORTVERSION:S|000$||}

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Write-once, read-many attributes for Moose
WWW=		https://metacpan.org/release/MooseX-SetOnce

LICENSE=	ART10 GPLv1+
LICENSE_COMB=	dual
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_RUN_DEPENDS=	p5-Moose>=0.90:devel/p5-Moose
TEST_DEPENDS=		p5-Test-Fatal>=0:devel/p5-Test-Fatal

USES=		perl5
USE_PERL5=	configure

NO_ARCH=	yes

.include <bsd.port.mk>
