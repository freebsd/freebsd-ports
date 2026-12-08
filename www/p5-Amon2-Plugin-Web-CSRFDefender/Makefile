PORTNAME=	Amon2-Plugin-Web-CSRFDefender
PORTVERSION=	7.03
PORTREVISION=	3
CATEGORIES=	www perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Perl extension for Amon2 anti CSRF filter
WWW=		https://metacpan.org/release/Amon2-Plugin-Web-CSRFDefender

LICENSE=	ART10 GPLv1+
LICENSE_COMB=	dual

DEPRECATED=	Depends on expiring www/p5-Amon2
EXPIRATION_DATE=2026-12-31

RUN_DEPENDS=	\
	p5-Amon2>0:www/p5-Amon2
BUILD_DEPENDS=	${RUN_DEPENDS}

USES=		cpe perl5
CPE_VENDOR=	tokuhirom
CPE_PRODUCT=	${PORTNAME:tl:S/-/\\:\\:/g}
CPE_TARGET_SW=	perl
USE_PERL5=	modbuildtiny
NO_ARCH=	YES

.include <bsd.port.mk>
