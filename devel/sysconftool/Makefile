PORTNAME=	sysconftool
PORTVERSION=	0.22
CATEGORIES=	devel
MASTER_SITES=	SF/courier/${PORTNAME}/${PORTVERSION}

MAINTAINER=	madpilot@FreeBSD.org
COMMENT=	Helps to install application configuration files
WWW=		https://www.Courier-MTA.org/sysconftool/

LICENSE=	GPL-3.0-only
LICENSE_FILE=	${WRKSRC}/COPYING.GPL

USES=		autoreconf perl5 tar:bzip2
GNU_CONFIGURE=	yes
GNU_CONFIGURE_MANPREFIX=${PREFIX}/share
NO_ARCH=	yes

.include <bsd.port.mk>
