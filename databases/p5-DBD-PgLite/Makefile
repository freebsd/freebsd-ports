PORTNAME=	DBD-PgLite
PORTVERSION=	0.11
PORTREVISION=	2
CATEGORIES=	databases perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	PostgreSQL emulation mode for SQLite
WWW=		https://metacpan.org/release/DBD-PgLite

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual

BUILD_RUN_DEPENDS=	p5-DBD-SQLite>=1.0:databases/p5-DBD-SQLite \
			p5-DBI>=1.30:databases/p5-DBI \
			p5-Text-Iconv>=1.0:converters/p5-Text-Iconv

USES=		perl5
USE_PERL5=	configure

.include <bsd.port.mk>
