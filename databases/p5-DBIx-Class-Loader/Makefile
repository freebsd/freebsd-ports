PORTNAME=	DBIx-Class-Loader
PORTVERSION=	0.21
PORTREVISION=	2
CATEGORIES=	databases perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Dynamic definition of DBIx::Class sub classes
WWW=		https://metacpan.org/release/DBIx-Class-Loader

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual

BUILD_RUN_DEPENDS=	p5-DBI>=1.3:databases/p5-DBI \
			p5-DBIx-Class>=0.04001:databases/p5-DBIx-Class \
			p5-Lingua-EN-Inflect>=0:textproc/p5-Lingua-EN-Inflect \
			p5-UNIVERSAL-require>=0.10:devel/p5-UNIVERSAL-require
TEST_DEPENDS=		p5-DBD-SQLite>=0:databases/p5-DBD-SQLite

USES=		perl5
USE_PERL5=	configure

.include <bsd.port.mk>
