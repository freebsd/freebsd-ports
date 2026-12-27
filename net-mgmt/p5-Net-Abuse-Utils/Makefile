PORTNAME=	Net-Abuse-Utils
DISTVERSION=	0.27
CATEGORIES=	net-mgmt perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:MIKEGRB
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Routines useful for processing network abuse
WWW=		https://metacpan.org/release/Net-Abuse-Utils

LICENSE=	ART10 GPLv1+
LICENSE_COMB=	dual
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_RUN_DEPENDS=	p5-Email-Address-XS>=0:mail/p5-Email-Address-XS \
			p5-Net-DNS>=0:dns/p5-Net-DNS \
			p5-Net-IP>=0:net-mgmt/p5-Net-IP \
			p5-Net-Whois-IP>=1.11:net/p5-Net-Whois-IP

USES=		perl5
USE_PERL5=	configure

NO_ARCH=	yes

post-install:
	${INSTALL_SCRIPT} ${WRKSRC}/examples/ip-info.pl ${STAGEDIR}${PREFIX}/sbin/

.include <bsd.port.mk>
