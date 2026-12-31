PORTNAME=	Class-DBI-Plugin-Pager
PORTVERSION=	0.566
PORTREVISION=	1
CATEGORIES=	databases perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Perl extension to paged queries for CDBI
WWW=		https://metacpan.org/release/Class-DBI-Plugin-Pager

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual

BUILD_RUN_DEPENDS=	p5-Class-DBI-Plugin-AbstractCount>=0:databases/p5-Class-DBI-Plugin-AbstractCount \
			p5-Class-DBI>=0:databases/p5-Class-DBI \
			p5-Data-Page>=0:databases/p5-Data-Page \
			p5-SQL-Abstract>=1.61:databases/p5-SQL-Abstract \
			p5-UNIVERSAL-require>=0:devel/p5-UNIVERSAL-require
TEST_DEPENDS=		p5-Text-Exception>0:devel/p5-Test-Exception

USES=		perl5
USE_PERL5=	configure

.include <bsd.port.mk>
