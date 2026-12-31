PORTNAME=	Class-DBI-Pg
PORTVERSION=	0.09
PORTREVISION=	4
CATEGORIES=	databases perl5
MASTER_SITES=	CPAN/Class/DMAKI
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Extensions to Class::DBI for PostgreSQL
WWW=		https://metacpan.org/release/Class-DBI-Pg

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual

BUILD_RUN_DEPENDS=	p5-Class-DBI>=0:databases/p5-Class-DBI \
			p5-DBD-Pg>=0:databases/p5-DBD-Pg

USES=		perl5
USE_PERL5=	modbuild

PORTDOCS=	Changes README

OPTIONS_DEFINE=	DOCS

post-install:
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
	${INSTALL_DATA} ${PORTDOCS:S|^|${WRKSRC}/|} ${STAGEDIR}${DOCSDIR}

.include <bsd.port.mk>
