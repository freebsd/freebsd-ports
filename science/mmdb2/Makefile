PORTNAME=	mmdb2
DISTVERSION=	2.0.24
CATEGORIES=	science

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	C++ toolkit for working with macromolecular coordinate files
WWW=		https://ccp4forge.rc-harwell.ac.uk/ccp4/mmdb2

LICENSE=	GPLv3 LGPL3
LICENSE_COMB=	dual
LICENSE_FILE_GPLv3=	${WRKSRC}/COPYING
LICENSE_FILE_LGPL3=	${WRKSRC}/COPYING.LESSER

USES=		gmake libtool
USE_LDCONFIG=	yes

USE_GITLAB=	yes
GL_SITE=	https://ccp4forge.rc-harwell.ac.uk
GL_ACCOUNT=	ccp4

GNU_CONFIGURE=	yes
CONFIGURE_ARGS=	--enable-shared --disable-static

INSTALL_TARGET=	install-strip

.include <bsd.port.mk>
