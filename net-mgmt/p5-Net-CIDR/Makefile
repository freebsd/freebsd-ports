PORTNAME=	Net-CIDR
PORTVERSION=	0.27
CATEGORIES=	net-mgmt perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Perl module to manipulate IPv4/IPv6 netblocks in CIDR notation
WWW=		https://metacpan.org/release/Net-CIDR

LICENSE=	ART10 GPLv1+
LICENSE_COMB=	dual

USES=		cpe perl5
CPE_VENDOR=	mrsam
CPE_PRODUCT=	${PORTNAME:tl:S/-/\\:\\:/g}
CPE_TARGET_SW=	perl
USE_PERL5=	configure

NO_ARCH=	yes

.include <bsd.port.mk>
