PORTNAME=	Convert-Bencode_XS
PORTVERSION=	0.06
PORTREVISION=	2
CATEGORIES=	converters perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Faster conversions to/from Bencode format
WWW=		https://metacpan.org/release/Convert-Bencode_XS

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual

RUN_DEPENDS=	p5-Convert-Bencode>=0:converters/p5-Convert-Bencode

USES=		perl5 shebangfix
USE_PERL5=	configure
SHEBANG_FILES=	extras/*.pl

OPTIONS_DEFINE=	EXAMPLES

post-install:
	${STRIP_CMD} ${STAGEDIR}${PREFIX}/${SITE_ARCH_REL}/auto/Convert/Bencode_XS/Bencode_XS.so
	@${MKDIR} ${STAGEDIR}${EXAMPLESDIR}
	${INSTALL_SCRIPT} ${WRKSRC}/extras/* ${STAGEDIR}${EXAMPLESDIR}

.include <bsd.port.mk>
