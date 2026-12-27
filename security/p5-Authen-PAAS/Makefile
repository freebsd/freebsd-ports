PORTNAME=	Authen-PAAS
DISTVERSION=	1.1.1
PORTREVISION=	2
CATEGORIES=	security perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:DANBERR
PKGNAMEPREFIX=	p5-

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	Perl Authentication & Authorization Service
WWW=		https://metacpan.org/release/DANBERR/Authen-PAAS-1.1.1

DEPRECATED=	Withdrawn from CPAN, documentation does not match code, use security/p5-Authen-Simple instead
EXPIRATION_DATE=	2027-01-27

LICENSE=	GPLv2

BUILD_RUN_DEPENDS=	p5-Config-Record>=1.1.0:devel/p5-Config-Record \
		p5-Log-Log4perl>=0:devel/p5-Log-Log4perl

USES=		perl5
USE_PERL5=	configure

.include <bsd.port.mk>
