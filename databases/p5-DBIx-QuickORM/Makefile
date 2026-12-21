PORTNAME=	DBIx-QuickORM
PORTVERSION=	0.000039
CATEGORIES=	databases perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:EXODIST
PKGNAMEPREFIX=	p5-

MAINTAINER=	sunpoet@FreeBSD.org
COMMENT=	ORM that quickly gives you what you need with minimal boilerplate, and easily extends to more complex use cases
WWW=		https://metacpan.org/dist/DBIx-QuickORM

LICENSE=	ART10 GPLv1+
LICENSE_COMB=	dual
LICENSE_FILEGPLv1+ =	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${RUN_DEPENDS}
RUN_DEPENDS=	p5-Atomic-Pipe>=0.033:devel/p5-Atomic-Pipe \
		p5-Cpanel-JSON-XS>=3.0224:converters/p5-Cpanel-JSON-XS \
		p5-DBD-SQLite>=1.70:databases/p5-DBD-SQLite \
		p5-DBI>=1.628:databases/p5-DBI \
		p5-DateTime>=0:devel/p5-DateTime \
		p5-DateTime-Format-ISO8601>=0:devel/p5-DateTime-Format-ISO8601 \
		p5-DateTime-Format-MySQL>=0.08:devel/p5-DateTime-Format-MySQL \
		p5-DateTime-Format-Pg>=0:devel/p5-DateTime-Format-Pg \
		p5-DateTime-TimeZone>=2.44:devel/p5-DateTime-TimeZone \
		p5-Getopt-Yath>=2.000011:devel/p5-Getopt-Yath \
		p5-Importer>=0.026:devel/p5-Importer \
		p5-Object-HashBase>=0.016:devel/p5-Object-HashBase \
		p5-Role-Tiny>=2.000003:devel/p5-Role-Tiny \
		p5-SQL-Abstract>=2.000003:databases/p5-SQL-Abstract \
		p5-UUID>=0.36:devel/p5-UUID

USES=		perl5
USE_PERL5=	configure

NO_ARCH=	yes

.include <bsd.port.mk>
