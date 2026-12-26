PORTNAME=	Sereal-Encoder
PORTVERSION=	7.013
CATEGORIES=	converters perl5
MASTER_SITES=	CPAN
MASTER_SITE_SUBDIR=	CPAN:YVES
PKGNAMEPREFIX=	p5-

MAINTAINER=	perl@FreeBSD.org
COMMENT=	Perl module for fast, powerful binary serialization (encoder)
WWW=		https://metacpan.org/pod/Sereal::Encoder

LICENSE=	Artistic-1.0 GPL-1.0-or-later
LICENSE_COMB=	dual

LIB_DEPENDS=	libzstd.so:archivers/zstd
TEST_DEPENDS=	p5-Sereal-Decoder>=${PORTVERSION}:converters/p5-Sereal-Decoder \
		p5-Test-Deep>=0:devel/p5-Test-Deep \
		p5-Test-Differences>=0,1:devel/p5-Test-Differences \
		p5-Test-LongString>=0:devel/p5-Test-LongString \
		p5-Test-Warn>=0:devel/p5-Test-Warn

USES=		cpe perl5
CPE_VENDOR=	yves
CPE_PRODUCT=	sereal\:\:encoder
CPE_TARGET_SW=	perl
USE_PERL5=	configure

CONFIGURE_ENV=	NO_ASM=no \
		USE_UNALIGNED=no
MAKE_ENV=	PASTHRU_DEFINE="-I${LOCALBASE}/include"
MAKE_JOBS_UNSAFE=	yes

PORTSCOUT=	limit:^[0-9\.]*$$

post-install:
	${STRIP_CMD} ${STAGEDIR}${PREFIX}/${SITE_ARCH_REL}/auto/Sereal/Encoder/Encoder.so

.include <bsd.port.mk>
