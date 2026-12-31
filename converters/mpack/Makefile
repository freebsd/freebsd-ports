PORTNAME=	mpack
PORTVERSION=	1.6
PORTREVISION=	5
CATEGORIES=	converters mail news
MASTER_SITES=	ftp://ftp.andrew.cmu.edu/pub/mpack/

MAINTAINER=	dinoex@FreeBSD.org
COMMENT=	External MIME packer/unpacker

LICENSE=	HPND-sell-variant

USES=		cpe

CPE_VENDOR=	mpack_project

GNU_CONFIGURE=	yes
GNU_CONFIGURE_MANPREFIX=	${PREFIX}/share

PLIST_FILES=	bin/mpack bin/munpack \
		share/man/man1/mpack.1.gz share/man/man1/munpack.1.gz

.include <bsd.port.mk>
