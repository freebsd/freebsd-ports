PORTNAME=	Convert-UUlib
DISTVERSION=	1.71
PORTEPOCH=	1
CATEGORIES=	converters perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:MLEHMANN
PKGNAMEPREFIX=	p5-
#DISTNAME=	${PORTNAME}-${PORTVERSION:S/0$//}

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Perl5 interface to the uulib library (a.k.a. uudeview/uuenview)
WWW=		https://metacpan.org/release/Convert-UUlib

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual
LICENSE_FILE_Artistic-1.0=	${WRKSRC}/COPYING.Artistic
LICENSE_FILE_GPL-1.0-or-later=	${WRKSRC}/COPYING.GNU

BUILD_RUN_DEPENDS=	p5-common-sense>=3.74:devel/p5-common-sense
BUILD_DEPENDS=		p5-Canary-Stability>=0:devel/p5-Canary-Stability

USES=		perl5
USE_CSTD=	c99
USE_PERL5=	configure

post-install:
	${STRIP_CMD} ${STAGEDIR}${PREFIX}/${SITE_ARCH_REL}/auto/Convert/UUlib/UUlib.so

.include <bsd.port.mk>
