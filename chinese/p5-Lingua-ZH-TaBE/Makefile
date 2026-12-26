PORTNAME=	Lingua-ZH-TaBE
PORTVERSION=	0.07
PORTREVISION=	5
CATEGORIES=	chinese perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Chinese processing via libtabe
WWW=		https://metacpan.org/release/Lingua-ZH-TaBE

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual

LIB_DEPENDS=	libtabe.so:chinese/libtabe

USES=		bdb perl5
OBSOLETE_BDB_VAR=	WITH_DB
USE_PERL5=	configure

CONFIGURE_ARGS=	DB="${BDB_LIB_NAME}"

.include <bsd.port.mk>
