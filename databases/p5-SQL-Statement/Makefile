PORTNAME=	SQL-Statement
PORTVERSION=	1.414
CATEGORIES=	databases perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Perl5 module for SQL parsing and processing
WWW=		https://metacpan.org/release/SQL-Statement

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual
LICENSE_FILE_Artistic-1.0=	${WRKSRC}/ARTISTIC-1.0
LICENSE_FILE_GPL-1.0-or-later=	${WRKSRC}/GPL-1

BUILD_RUN_DEPENDS=	p5-Clone>=0.30:devel/p5-Clone \
			p5-Module-Runtime>=0:devel/p5-Module-Runtime \
			p5-Params-Util>=1.00:devel/p5-Params-Util

USES=		perl5
USE_PERL5=	configure

NO_ARCH=	yes

.include <bsd.port.mk>
