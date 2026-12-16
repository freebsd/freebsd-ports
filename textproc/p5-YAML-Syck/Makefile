PORTNAME=	YAML-Syck
DISTVERSION=	1.47
CATEGORIES=	textproc perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:TODDR
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Fast, lightweight YAML and JSON loader and dumper
WWW=		https://metacpan.org/release/YAML-Syck

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/COPYING

USES=		cpe perl5
CPE_VENDOR=	toddr
CPE_PRODUCT=	${PORTNAME:tl:S/-/\\:\\:/g}
CPE_TARGET_SW=	perl
USE_PERL5=	configure

post-install:
	${STRIP_CMD} ${STAGEDIR}${PREFIX}/${SITE_ARCH_REL}/auto/YAML/Syck/Syck.so

.include <bsd.port.mk>
