PORTNAME=	Asm-Preproc
PORTVERSION=	1.03
CATEGORIES=	devel perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Preprocessor to be called from an assembler
WWW=		https://metacpan.org/dist/Asm-Preproc

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual

RUN_DEPENDS=	p5-Class-Accessor>=0.51:devel/p5-Class-Accessor \
		p5-Data-Dump>=1.23:devel/p5-Data-Dump \
		p5-Iterator-Simple-Lookahead>=0.09:devel/p5-Iterator-Simple-Lookahead \
		p5-Text-Template>=1.55:textproc/p5-Text-Template

USES=		perl5
USE_PERL5=	configure

NO_ARCH=	yes

.include <bsd.port.mk>
