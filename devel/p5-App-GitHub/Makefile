PORTNAME=	App-GitHub
PORTVERSION=	1.0.1
PORTREVISION=	1
CATEGORIES=	devel perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	GitHub Command Tools
WWW=		https://metacpan.org/release/App-GitHub

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_RUN_DEPENDS=	p5-JSON-XS>=2.3:converters/p5-JSON-XS \
			p5-Moose>=0:devel/p5-Moose \
			p5-Net-GitHub>=0.12:net/p5-Net-GitHub

USES=		perl5
USE_PERL5=	configure

.include <bsd.port.mk>
