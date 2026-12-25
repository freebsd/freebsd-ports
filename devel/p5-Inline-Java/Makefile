PORTNAME=	Inline-Java
DISTVERSION=	0.550
CATEGORIES=	devel java perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:ETJ
PKGNAMEPREFIX=	p5-
DISTNAME=	${PORTNAME}-${DISTVERSION:S|0$||}

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Write Perl subroutines and classes in Java
WWW=		https://metacpan.org/release/Inline-Java

LICENSE=	ARTPERL10

BUILD_RUN_DEPENDS=	p5-Inline-C>=0.62:devel/p5-Inline-C \
			p5-Inline>=0.68:devel/p5-Inline

USES=		java perl5
JAVA_OS=	native
USE_PERL5=	configure

CONFIGURE_ARGS=	</dev/null \
		J2SDK=${JAVA_HOME}

MAKE_JOBS_UNSAFE=	yes

.include <bsd.port.mk>
