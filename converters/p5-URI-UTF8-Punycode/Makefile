PORTNAME=	URI-UTF8-Punycode
DISTVERSION=	1.05
PORTREVISION=	1
CATEGORIES=	converters perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	Punycode conversion of UTF-8 string
WWW=		https://metacpan.org/release/URI-UTF8-Punycode

LICENSE=	GPLv3

DEPRECATED=	Superseded by Net::IDN::Punycode, use textproc/p5-Net-IDN-Encode instead
EXPIRATION_DATE=	2027-01-13

USES=		perl5
USE_PERL5=	configure

post-install:
	${STRIP_CMD} ${STAGEDIR}${SITE_ARCH}/auto/URI/UTF8/Punycode/Punycode.so

.include <bsd.port.mk>
