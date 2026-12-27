PORTNAME=	Net-SFTP
PORTVERSION=	0.12
PORTREVISION=	2
CATEGORIES=	net perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Perl5 module implementing Secure File Transfer Protocol client
WWW=		https://metacpan.org/release/Net-SFTP

LICENSE=	ART10 GPLv1+
LICENSE_COMB=	dual
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_RUN_DEPENDS=	p5-Math-Int64>0:math/p5-Math-Int64 \
			p5-Net-SSH-Perl>=0:net/p5-Net-SSH-Perl

NO_ARCH=	yes
USES=		perl5
USE_PERL5=	configure

.include <bsd.port.mk>
