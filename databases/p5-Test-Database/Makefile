PORTNAME=	Test-Database
PORTVERSION=	1.113
PORTREVISION=	1
CATEGORIES=	databases perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Database handles ready for testing
WWW=		https://metacpan.org/release/Test-Database

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_RUN_DEPENDS=	p5-DBI>=0:databases/p5-DBI \
			p5-File-HomeDir>=0.84:devel/p5-File-HomeDir \
			p5-YAML-Tiny>=0:textproc/p5-YAML-Tiny

USES=		perl5
USE_PERL5=	configure

.include <bsd.port.mk>
