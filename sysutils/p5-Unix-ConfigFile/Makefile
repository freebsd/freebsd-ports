PORTNAME=	Unix-ConfigFile
DISTVERSION=	0.06
PORTREVISION=	2
CATEGORIES=	sysutils perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	Perl modules that provides a simple interface to reading /etc files
WWW=		https://metacpan.org/release/Unix-ConfigFile

LICENSE=	ART10 GPLv1+
LICENSE_COMB=	dual

DEPRECATED=	Unix::AliasFile fails to compile; editing /etc/passwd directly is wrong on FreeBSD (use pw(8))
EXPIRATION_DATE=	2027-01-18

USES=		perl5
USE_PERL5=	configure

.include <bsd.port.mk>
