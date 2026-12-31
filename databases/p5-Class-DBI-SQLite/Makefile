PORTNAME=	Class-DBI-SQLite
PORTVERSION=	0.11
PORTREVISION=	2
CATEGORIES=	databases perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Extension to Class::DBI for sqlite
WWW=		https://metacpan.org/release/Class-DBI-SQLite

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual

BUILD_RUN_DEPENDS=	p5-Class-DBI>=0:databases/p5-Class-DBI \
			p5-Clone>=0:devel/p5-Clone \
			p5-DBD-SQLite>=0:databases/p5-DBD-SQLite \
			p5-Ima-DBI>=0:databases/p5-Ima-DBI \
			p5-SQL-Statement>=0:databases/p5-SQL-Statement

USES=		perl5
USE_PERL5=	configure

PORTDOCS=	Changes

OPTIONS_DEFINE=	DOCS

post-install:
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
	${INSTALL_DATA} ${PORTDOCS:S|^|${WRKSRC}/|} ${STAGEDIR}${DOCSDIR}

.include <bsd.port.mk>
