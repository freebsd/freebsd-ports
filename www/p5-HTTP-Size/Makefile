PORTNAME=	HTTP-Size
DISTVERSION=	1.153
CATEGORIES=	www perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:BDFOY
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Get the byte size of an internet resource
WWW=		https://metacpan.org/release/HTTP-Size

LICENSE=	ART20
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_RUN_DEPENDS=	p5-HTML-SimpleLinkExtor>=0:www/p5-HTML-SimpleLinkExtor \
			p5-HTTP-Message>=0:www/p5-HTTP-Message \
			p5-libwww>=0:www/p5-libwww \
			p5-URI>=0:net/p5-URI

USES=		perl5
USE_PERL5=	configure

NO_ARCH=	yes

.include <bsd.port.mk>
