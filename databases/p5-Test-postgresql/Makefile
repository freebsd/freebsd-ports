PORTNAME=	Test-postgresql
PORTVERSION=	0.09
PORTREVISION=	3
CATEGORIES=	databases perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Perl extension of postgresql runner for tests
WWW=		https://metacpan.org/release/SYSPETE/Test-postgresql-0.091

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual

BUILD_RUN_DEPENDS=	p5-Class-Accessor-Lite>0:devel/p5-Class-Accessor-Lite \
			p5-DBD-Pg>0:databases/p5-DBD-Pg \
			p5-DBI>0:databases/p5-DBI
TEST_DEPENDS=		p5-Test-SharedFork>=0.06:devel/p5-Test-SharedFork

USES=		perl5
USE_PERL5=	configure

.include <bsd.port.mk>
