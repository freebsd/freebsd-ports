PORTNAME=	crackpkcs12
PORTVERSION=	0.2.11
CATEGORIES=	security
MASTER_SITES=	SF/${PORTNAME}/${PORTVERSION}

MAINTAINER=	ehaupt@FreeBSD.org
COMMENT=	Multithreaded program to crack PKCS\#12 files
WWW=		https://crackpkcs12.sourceforge.net/

LICENSE=	GPL-3.0-or-later
LICENSE_FILE=	${WRKSRC}/COPYING

USES=		autoreconf ssl
GNU_CONFIGURE=	yes

PLIST_FILES=	bin/crackpkcs12

post-patch:
	@${REINPLACE_CMD} -e '/^PKG_CHECK_MODULES/d' ${WRKSRC}/configure.in

.include <bsd.port.mk>
