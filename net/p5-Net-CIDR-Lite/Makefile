PORTNAME=	Net-CIDR-Lite
PORTVERSION=	0.24
CATEGORIES=	net perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:STIGTSP
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Perl extension for merging IPv4 or IPv6 CIDR addresses
WWW=		https://metacpan.org/release/Net-CIDR-Lite

LICENSE=	ART10 GPLv1+
LICENSE_COMB=	dual

USES=		cpe perl5
CPE_VENDOR=	stigtsp
CPE_PRODUCT=	${PORTNAME:tl:S/-/\\:\\:/g}
CPE_TARGET_SW=	perl
USE_PERL5=	configure

NO_ARCH=	yes

.include <bsd.port.mk>
