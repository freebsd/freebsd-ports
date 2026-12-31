PORTNAME=	DBIx-TableHash
PORTVERSION=	1.05
PORTREVISION=	2
CATEGORIES=	databases perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:CHTHORMAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Tie a hash to a MySQL table plus SQL utilities
WWW=		https://christhorman.com/projects/perl/DBIx-TableHash/

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual

BUILD_RUN_DEPENDS=	${DBD_MYSQL}

USES=		mysql perl5
USE_PERL5=	configure

.include <bsd.port.mk>
