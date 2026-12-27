PORTNAME=	PGP
DISTVERSION=	0.3a
PORTREVISION=	3
CATEGORIES=	security perl5
MASTER_SITES=	CPAN
PKGNAMEPREFIX=	p5-

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	Perl5 module to work with PGP messages
WWW=		https://metacpan.org/release/PGP

DEPRECATED=	Fails to compile, and requires PGP 2.x which is no longer in the tree; use security/p5-GnuPG-Interface instead
EXPIRATION_DATE=	2027-01-27
ONLY_FOR_ARCHS=		amd64 i386 powerpc64 powerpc64le

RUN_DEPENDS=	pgpin:security/pgpin

USES=		perl5
USE_PERL5=	configure

PORTSCOUT=	skipv:1.0

post-patch:
	@${REINPLACE_CMD} -e 's|WriteMakefile;|WriteMakefile( 'NAME' => "PGP::Pipe" );|' \
		${WRKSRC}/Makefile.PL
	@${REINPLACE_CMD} -e '/^=over 4/d' ${WRKSRC}/PGP/Pipe.pm

pre-configure:
	@${CP} ${WRKSRC}/PGP/Pipe.pm ${WRKSRC}

.include <bsd.port.mk>
