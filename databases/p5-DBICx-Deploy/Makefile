PORTNAME=	DBICx-Deploy
PORTVERSION=	0.02
PORTREVISION=	4
CATEGORIES=	databases perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:JROCKWAY
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Perl 5 module to deploy a DBIx::Class schema
WWW=		https://metacpan.org/release/DBICx-Deploy

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual

BUILD_RUN_DEPENDS=	p5-DBIx-Class>=0.07003:databases/p5-DBIx-Class \
			p5-SQL-Translator>=0:databases/p5-SQL-Translator
BUILD_DEPENDS=		p5-DBD-SQLite>=0:databases/p5-DBD-SQLite
NO_ARCH=		yes
USES=			perl5
USE_PERL5=		configure

.include <bsd.port.mk>
