PORTNAME=	bcmatroska2
DISTVERSION=	5.4.126
CATEGORIES=	multimedia

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	Belledonne Communications Matroska media container support
WWW=		https://gitlab.linphone.org/BC/public/bcmatroska2

LICENSE=	BSD-3-Clause GPL-2.0-or-later
LICENSE_COMB=	multi

LIB_DEPENDS=	libbctoolbox.so:net/bctoolbox \
		libbcunit.so:devel/bcunit

USES=		cmake compiler:c++17-lang
USE_GITLAB=	yes
GL_SITE=	https://gitlab.linphone.org/BC
GL_ACCOUNT=	public
USE_LDCONFIG=	yes

CMAKE_ON=	BUILD_SHARED_LIBS

PORTSCOUT=	ignore:1

.include <bsd.port.mk>
