PORTNAME=	bcunit
DISTVERSION=	5.4.126
CATEGORIES=	devel

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	Fork of defunct project CUnit, with several fixes and patches applied
WWW=		https://gitlab.linphone.org/BC/public/bcunit

LICENSE=	LGPL-2.0-or-later GPL-2.0-or-later
LICENSE_COMB=	multi
LICENSE_FILE_LGPL-2.0-or-later=	${WRKSRC}/COPYING

USES=		cmake pathfix pkgconfig
USE_GITLAB=	yes
GL_SITE=	https://gitlab.linphone.org/BC
GL_ACCOUNT=	public
USE_LDCONFIG=	yes

CMAKE_ON=	BUILD_SHARED_LIBS

PORTSCOUT=	ignore:1

.include <bsd.port.mk>
