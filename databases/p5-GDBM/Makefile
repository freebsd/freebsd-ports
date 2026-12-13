PORTNAME=	GDBM
PORTVERSION=	1.24
CATEGORIES=	databases perl5
MASTER_SITES=	CPAN/../../src/5.0
PKGNAMEPREFIX=	p5-
DISTNAME=	perl-5.42.3
DIST_SUBDIR=	perl

MAINTAINER=	perl@FreeBSD.org
COMMENT=	GNU Data Base Manager (gdbm) interface

LIB_DEPENDS=	libgdbm.so:databases/gdbm

EXTRACT_AFTER_ARGS=	${DISTNAME}/ext/GDBM_File ${DISTNAME}/t/lib

CFLAGS+=	-I${LOCALBASE}/include
USES=		perl5 tar:xz
USE_PERL5=	configure
WRKSRC_SUBDIR=	ext/GDBM_File

post-install:
	${STRIP_CMD} ${STAGEDIR}${PREFIX}/${SITE_ARCH_REL}/auto/GDBM_File/GDBM_File.so

.include <bsd.port.mk>
