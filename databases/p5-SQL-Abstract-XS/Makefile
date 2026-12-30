PORTNAME=	SQL-Abstract-XS
PORTVERSION=	1.01
CATEGORIES=	databases perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:SRI
PKGNAMEPREFIX=	p5-

MAINTAINER=	sunpoet@FreeBSD.org
COMMENT=	Very experimental and very fast SQL generation
WWW=		https://metacpan.org/dist/SQL-Abstract-XS

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual
LICENSE_FILE_GPL-1.0-or-later=	${WRKSRC}/LICENSE

USES=		perl5
USE_PERL5=	configure

post-install:
	${STRIP_CMD} ${STAGEDIR}${PREFIX}/${SITE_ARCH_REL}/auto/SQL/Abstract/XS/XS.so

.include <bsd.port.mk>
