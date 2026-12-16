PORTNAME=	FAQ-OMatic
DISTVERSION=	2.719
PORTREVISION=	2
CATEGORIES=	www perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	Perl API to manipulate FAQ-O-Matics
WWW=		https://metacpan.org/release/FAQ-OMatic

LICENSE=	GPLv2

DEPRECATED=	Unmaintained CGI web application with no CSRF protection and no security releases
EXPIRATION_DATE=	2026-12-29

USES=		perl5
USE_PERL5=	configure

post-install:
	@${CAT} ${WRKSRC}/install.notes

.include <bsd.port.mk>
