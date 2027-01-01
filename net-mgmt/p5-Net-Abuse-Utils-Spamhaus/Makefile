PORTNAME=	Net-Abuse-Utils-Spamhaus
DISTVERSION=	0.09
PORTREVISION=	1
CATEGORIES=	net-mgmt perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	Routines useful for checking data against the spamhaus blacklists
WWW=		https://metacpan.org/release/Net-Abuse-Utils-Spamhaus

LICENSE=	ART10 GPLv1+
LICENSE_COMB=	dual

DEPRECATED=	Does not understand current Spamhaus return codes (self-reports 'needs updating')
EXPIRATION_DATE=2027-01-31

BUILD_DEPENDS=	${RUN_DEPENDS}
RUN_DEPENDS=	p5-Net-DNS>=0.72:dns/p5-Net-DNS

USES=		perl5
USE_PERL5=	configure
NO_ARCH=	yes

.include <bsd.port.mk>
