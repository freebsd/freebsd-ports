PORTNAME=	Dancer2-Plugin-Database
PORTVERSION=	2.17
CATEGORIES=	databases perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Easy database connections for Dancer2 applications
WWW=		https://metacpan.org/release/Dancer2-Plugin-Database

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual

BUILD_RUN_DEPENDS=	p5-Dancer-Plugin-Database-Core>=0.16:databases/p5-Dancer-Plugin-Database-Core \
			p5-Dancer2>=0.166001:www/p5-Dancer2
TEST_DEPENDS=		p5-DBD-SQLite>=0:databases/p5-DBD-SQLite \
			p5-DBI>=0:databases/p5-DBI \
			p5-HTTP-Message>=0:www/p5-HTTP-Message \
			p5-Plack>=1.0032:www/p5-Plack

USES=		perl5
USE_PERL5=	configure

NO_ARCH=	yes

.include <bsd.port.mk>
