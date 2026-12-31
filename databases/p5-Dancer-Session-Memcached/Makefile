PORTNAME=	Dancer-Session-Memcached
PORTVERSION=	0.202
CATEGORIES=	databases perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Memcached-based session backend for Dancer
WWW=		https://metacpan.org/release/Dancer-Session-Memcached

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_RUN_DEPENDS=	p5-Cache-Memcached>=0:databases/p5-Cache-Memcached \
			p5-Dancer>=0:www/p5-Dancer

USES=		perl5
USE_PERL5=	configure

NO_ARCH=	yes

.include <bsd.port.mk>
