PORTNAME=	DBIx-Skinny-Schema-Loader
PORTVERSION=	0.25
PORTREVISION=	1
CATEGORIES=	databases perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:NEKOYA
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Perl extension to load schema for DBIx::Skinny
WWW=		https://metacpan.org/release/DBIx-Skinny-Schema-Loader

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual

BUILD_RUN_DEPENDS=	p5-DBIx-Skinny>=0.0733:databases/p5-DBIx-Skinny
TEST_DEPENDS=		p5-Class-Data-Inheritable>=0:devel/p5-Class-Data-Inheritable \
			p5-DBD-SQLite>=0:databases/p5-DBD-SQLite \
			p5-Test-Exception>=0:devel/p5-Test-Exception

USES=		perl5
USE_PERL5=	configure

.include <bsd.port.mk>
