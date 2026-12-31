PORTNAME=	DBICx-TestDatabase
PORTVERSION=	0.05
PORTREVISION=	2
CATEGORIES=	databases perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:JROCKWAY
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Module to create temporary database from a DBIx::Class::Schema
WWW=		https://metacpan.org/release/DBICx-TestDatabase

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual

BUILD_RUN_DEPENDS=	p5-DBD-SQLite>=1.29:databases/p5-DBD-SQLite \
			p5-SQL-Translator>=0:databases/p5-SQL-Translator
TEST_DEPENDS=		p5-DBIx-Class>=0.07005:databases/p5-DBIx-Class

USES=		perl5
USE_PERL5=	configure

NO_ARCH=	yes

.include <bsd.port.mk>
