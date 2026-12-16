PORTNAME=	Net-CIDR-Set
PORTVERSION=	0.13
PORTREVISION=	1
CATEGORIES=	net perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	anes@anes.su
COMMENT=	Manipulate sets of IP addresses
WWW=		https://metacpan.org/release/Net-CIDR-Set

LICENSE=	GPLv2 ART20
LICENSE_COMB=	dual

USES=		cpe perl5
CPE_VENDOR=	rrwo
CPE_PRODUCT=	${PORTNAME:tl:S/-/\\:\\:/g}
CPE_TARGET_SW=	perl
USE_PERL5=	modbuild

.include <bsd.port.mk>
