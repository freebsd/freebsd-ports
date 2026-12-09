PORTNAME=	libvibrant
DISTVERSION=	1.1.1
CATEGORIES=	x11

MAINTAINER=	quardinimus@gmail.com
COMMENT=	Adjust color saturation of X11 outputs
WWW=		https://github.com/libvibrant/libvibrant

LICENSE=	GPLv3+ MIT
LICENSE_COMB=	multi
LICENSE_FILE_GPLv3+ =	${WRKSRC}/LICENSE
LICENSE_FILE_MIT=	${WRKSRC}/NOTICE

USES=		cmake xorg
USE_GITHUB=	yes
GH_ACCOUNT=	libvibrant
USE_LDCONFIG=	yes
USE_XORG=	ice sm x11 xext xrandr

.include <bsd.port.mk>
