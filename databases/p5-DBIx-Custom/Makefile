PORTNAME=	DBIx-Custom
DISTVERSION=	0.4500
CATEGORIES=	databases perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:KIMOTO
PKGNAMEPREFIX=	p5-
DISTNAME=	${PORTNAME}-${PORTVERSION:C/00$//}

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Customizable DBI
WWW=		https://metacpan.org/release/DBIx-Custom

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual

BUILD_RUN_DEPENDS=	p5-DBD-SQLite>=1.25:databases/p5-DBD-SQLite \
			p5-DBI>=1.60.5:databases/p5-DBI \
			p5-DBIx-Connector>=0.56:databases/p5-DBIx-Connector \
			p5-Object-Simple>=3.1000:devel/p5-Object-Simple

USES=		perl5
USE_PERL5=	configure

NO_ARCH=	yes

.include <bsd.port.mk>
