PORTNAME=	DBIx-Inspector
PORTVERSION=	0.13
CATEGORIES=	databases perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:TOKUHIROM
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Perl extension to get information from $dbh
WWW=		https://metacpan.org/release/DBIx-Inspector

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual

BUILD_RUN_DEPENDS=	p5-Class-Accessor-Lite>0:devel/p5-Class-Accessor-Lite \
			p5-DBI>0:databases/p5-DBI
TEST_DEPENDS=		p5-DBD-SQLite>0:databases/p5-DBD-SQLite \
			p5-Test-Requires>0:devel/p5-Test-Requires \
			p5-Test-Simple>=0.94:devel/p5-Test-Simple

USES=		perl5
USE_PERL5=	modbuildtiny

NO_ARCH=	yes

.include <bsd.port.mk>
