PORTNAME=	Apache-DBI
PORTVERSION=	1.12
PORTREVISION=	2
CATEGORIES=	www databases perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	DBI persistent connection, authentication and authorization
WWW=		https://metacpan.org/release/Apache-DBI

LICENSE=	ART10 GPLv1+
LICENSE_COMB=	dual

BUILD_RUN_DEPENDS=	${APACHE_PKGNAMEPREFIX}mod_perl2>=0:www/mod_perl2 \
			p5-DBI>=0:databases/p5-DBI

CONFLICTS=	p5-Apache-DBI-mp[12]*

USES=		apache perl5
USE_PERL5=	configure

.include <bsd.port.mk>
