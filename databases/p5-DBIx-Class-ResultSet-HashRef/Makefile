PORTNAME=	DBIx-Class-ResultSet-HashRef
PORTVERSION=	1.002
PORTREVISION=	1
CATEGORIES=	databases perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Adds syntactic sugar to skip the fancy objects
WWW=		https://metacpan.org/release/DBIx-Class-ResultSet-HashRef

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual

BUILD_RUN_DEPENDS=	p5-DBIx-Class>=0.04001:databases/p5-DBIx-Class
TEST_DEPENDS=		p5-DBD-SQLite>=0:databases/p5-DBD-SQLite \
			p5-SQL-Translator>=0:databases/p5-SQL-Translator

USES=		perl5
USE_PERL5=	configure

.include <bsd.port.mk>
