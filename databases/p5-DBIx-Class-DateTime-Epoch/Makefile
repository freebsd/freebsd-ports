PORTNAME=	DBIx-Class-DateTime-Epoch
PORTVERSION=	0.10
PORTREVISION=	1
CATEGORIES=	databases perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Automatic inflation/deflation of epoch-based DateTime objects
WWW=		https://metacpan.org/release/DBIx-Class-DateTime-Epoch

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual

BUILD_RUN_DEPENDS=	p5-DateTime>=0:devel/p5-DateTime \
			p5-DBIx-Class-TimeStamp>=0.07:databases/p5-DBIx-Class-TimeStamp \
			p5-DBIx-Class>=0.08103:databases/p5-DBIx-Class
TEST_DEPENDS=		p5-DateTime-Format-SQLite>=0:devel/p5-DateTime-Format-SQLite \
			p5-DBICx-TestDatabase>=0:databases/p5-DBICx-TestDatabase

USES=		perl5
USE_PERL5=	configure

.include <bsd.port.mk>
