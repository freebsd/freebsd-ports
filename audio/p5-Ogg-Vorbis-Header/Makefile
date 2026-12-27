PORTNAME=	Ogg-Vorbis-Header
PORTVERSION=	0.11
CATEGORIES=	audio perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Fetch/manipulate information from Ogg-Vorbis audio files
WWW=		https://metacpan.org/release/Ogg-Vorbis-Header

LICENSE=	GPL-2.0-or-later
LICENSE_FILE=	${WRKSRC}/LICENSE.GPL

BUILD_RUN_DEPENDS=	p5-Inline-C>=0:devel/p5-Inline-C \
			p5-Inline>=0.44:devel/p5-Inline
LIB_DEPENDS=		libogg.so:audio/libogg \
			libvorbis.so:audio/libvorbis

USES=		perl5
USE_PERL5=	configure

MAKE_JOBS_UNSAFE=	yes

post-install:
	${STRIP_CMD} ${STAGEDIR}${PREFIX}/${SITE_ARCH_REL}/auto/Ogg/Vorbis/Header/Header.so

.include <bsd.port.mk>
