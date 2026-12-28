PORTNAME=	sidplayfp
DISTVERSION=	3.4.0
CATEGORIES=	audio
MASTER_SITES=	https://github.com/lib${PORTNAME}/${PORTNAME}/releases/download/v${DISTVERSION}/

MAINTAINER=	ehaupt@FreeBSD.org
COMMENT=	Console SID/MUS player using sidplayfp
WWW=		https://github.com/libsidplayfp/sidplayfp

LICENSE=	GPL-2.0-only
LICENSE_FILE=	${WRKSRC}/COPYING

LIB_DEPENDS=	libstilview.so:audio/libsidplayfp

USES=		compiler:c++17-lang localbase:ldflags pkgconfig
GNU_CONFIGURE=	yes

PLIST_FILES=	bin/sidplayfp \
		bin/stilview \
		share/man/man1/sidplayfp.1.gz \
		share/man/man1/stilview.1.gz \
		share/man/man5/sidplayfp.ini.5.gz

.include <bsd.port.mk>
