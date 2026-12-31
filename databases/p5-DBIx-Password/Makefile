PORTNAME=	DBIx-Password
PORTVERSION=	1.9
PORTREVISION=	1
CATEGORIES=	databases perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Allows you to create a global password file for DB passwords
WWW=		https://metacpan.org/release/DBIx-Password

LICENSE=	DBIx-Password
LICENSE_NAME=	DBIx::Password License (BSD-style)
LICENSE_FILE=	${WRKSRC}/LICENSE
LICENSE_PERMS=	dist-mirror dist-sell pkg-mirror pkg-sell auto-accept

BUILD_RUN_DEPENDS=	p5-DBI>=0:databases/p5-DBI

USES=		perl5
USE_PERL5=	configure

.include <bsd.port.mk>
