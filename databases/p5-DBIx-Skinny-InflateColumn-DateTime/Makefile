PORTNAME=	DBIx-Skinny-InflateColumn-DateTime
PORTVERSION=	0.06
PORTREVISION=	1
CATEGORIES=	databases perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Perl extension to inflate/deflate DateTime for DBIx::Skinny
WWW=		https://metacpan.org/release/DBIx-Skinny-InflateColumn-DateTime

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual

BUILD_RUN_DEPENDS=	p5-DateTime-Format-MySQL>0:devel/p5-DateTime-Format-MySQL \
			p5-DateTime-Format-Strptime>0:devel/p5-DateTime-Format-Strptime \
			p5-DateTime-TimeZone>0:devel/p5-DateTime-TimeZone \
			p5-DateTime>0:devel/p5-DateTime \
			p5-DBD-SQLite>0:databases/p5-DBD-SQLite \
			p5-DBIx-Skinny>=0.05:databases/p5-DBIx-Skinny
TEST_DEPENDS=		p5-DBD-Mock>=0:databases/p5-DBD-Mock

USES=		perl5
USE_PERL5=	configure

NO_ARCH=	yes

.include <bsd.port.mk>
