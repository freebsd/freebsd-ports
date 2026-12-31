PORTNAME=	Teng
PORTVERSION=	0.34
CATEGORIES=	databases perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:ANATOFUZ
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Perl extension for simple DBI wrapper/ORMapper
WWW=		https://metacpan.org/release/Teng

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_RUN_DEPENDS=	p5-Class-Accessor-Lite>=0.05:devel/p5-Class-Accessor-Lite \
			p5-Class-Load>=0.06:devel/p5-Class-Load \
			p5-Data-Page-NoTotalEntries>=0.02:devel/p5-Data-Page-NoTotalEntries \
			p5-Data-Page>0:databases/p5-Data-Page \
			p5-DBI>0:databases/p5-DBI \
			p5-DBIx-Inspector>=0.06:databases/p5-DBIx-Inspector \
			p5-DBIx-TransactionManager>=1.06:databases/p5-DBIx-TransactionManager \
			p5-SQL-Maker>=0.14:databases/p5-SQL-Maker
TEST_DEPENDS=		p5-Class-Method-Modifiers>0:devel/p5-Class-Method-Modifiers \
			p5-DBD-SQLite>=1.12:databases/p5-DBD-SQLite \
			p5-Test-Mock-Guard>=0.10:devel/p5-Test-Mock-Guard \
			p5-Test-Requires>0:devel/p5-Test-Requires \
			p5-Test-SharedFork>=0.06:devel/p5-Test-SharedFork \
			p5-Test-Simple>=0.96:devel/p5-Test-Simple

USES=		perl5
USE_PERL5=	modbuildtiny
NO_ARCH=	YES

.include <bsd.port.mk>
