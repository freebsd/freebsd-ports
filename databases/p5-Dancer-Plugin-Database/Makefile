PORTNAME=	Dancer-Plugin-Database
PORTVERSION=	2.13
CATEGORIES=	databases perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Easy database connections for Dancer applications
WWW=		https://metacpan.org/release/Dancer-Plugin-Database

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual

BUILD_RUN_DEPENDS=	p5-Dancer-Plugin-Database-Core>=0.16:databases/p5-Dancer-Plugin-Database-Core \
			p5-Dancer>=1.3050:www/p5-Dancer \
			p5-DBI>=0:databases/p5-DBI
TEST_DEPENDS=		p5-DBD-SQLite>=0:databases/p5-DBD-SQLite

USES=		perl5
USE_PERL5=	configure

NO_ARCH=	yes

.include <bsd.port.mk>
