PORTNAME=	tokyotyrant
PORTVERSION=	1.16
PORTREVISION=	3
CATEGORIES=	databases perl5
MASTER_SITES=	https://dbmx.net/${PORTNAME}/perlpkg/
PKGNAMEPREFIX=	p5-
DISTNAME=	${PORTNAME}-perl-${PORTVERSION}

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Perl5 interface to the TokyoTyrant
WWW=		https://dbmx.net/tokyotyrant/

LICENSE=	LGPL-2.1-or-later

BUILD_DEPENDS=	tokyotyrant>=1.1.40:databases/tokyotyrant
LIB_DEPENDS=	libtokyotyrant.so:databases/tokyotyrant

USES=		perl5 shebangfix
USE_PERL5=	configure
SHEBANG_FILES=	tcrtest.pl ttutest.pl

NO_ARCH=	yes

.include <bsd.port.mk>
