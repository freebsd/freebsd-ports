PORTNAME=	DBD-SQLite2
PORTVERSION=	0.38
CATEGORIES=	databases perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Provides access to SQLite2 databases through the DBI
WWW=		https://www.sqlite.org/

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual

BUILD_RUN_DEPENDS=	p5-DBI>=1.625:databases/p5-DBI

USES=		cpe perl5
CPE_VENDOR=	sqlite
CPE_PRODUCT=	sqlite
# Bundled SQLite version; recheck when updating DBD-SQLite2.
CPE_VERSION=	2.8.15
USE_PERL5=	configure

post-patch:
	@${RM} ${WRKSRC}/getsqlite.pl

post-install:
	${STRIP_CMD} ${STAGEDIR}${PREFIX}/${SITE_ARCH_REL}/auto/DBD/SQLite2/SQLite2.so

.include <bsd.port.mk>
