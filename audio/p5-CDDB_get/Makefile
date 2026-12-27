PORTNAME=	CDDB_get
PORTVERSION=	2.28
PORTREVISION=	3
PORTEPOCH=	1
CATEGORIES=	audio perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:FONKIE
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	High-level interface to the Compact Disc Database
WWW=		https://metacpan.org/release/CDDB_get

LICENSE=	Artistic-1.0 GPL-2.0-or-later
LICENSE_COMB=	dual
LICENSE_FILE_Artistic-1.0=	${WRKSRC}/Artistic
LICENSE_FILE_GPL-2.0-or-later=	${WRKSRC}/Copying

USES=		perl5 shebangfix
USE_PERL5=	configure

NO_ARCH=	yes

PORTSCOUT=	skipv:2.28.1

SHEBANG_FILES=	cddb.pl

.include <bsd.port.mk>
