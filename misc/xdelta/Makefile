PORTNAME=	xdelta
PORTVERSION=	1.2.2
PORTREVISION=	0
CATEGORIES=	misc devel
# Not USE_GITHUB because we want to grab the release
MASTER_SITES=	https://github.com/jmacd/${PORTNAME}/releases/download/v${PORTVERSION}/

MAINTAINER=	ports@FreeBSD.org
COMMENT=	Diff/patch utility for binary files
WWW=		https://github.com/jmacd/xdelta

LICENSE=	GPL-2.0-or-later
LICENSE_FILE=	${WRKSRC}/COPYING

USES=		cmake gnome pkgconfig
USE_GNOME=	glib20
GNU_CONFIGURE=	yes
GNU_CONFIGURE_MANPREFIX=${PREFIX}/share
USE_LDCONFIG=	yes

post-install:
	${INSTALL_MAN} ${WRKSRC}/doc/xdelta.1 \
		${STAGEDIR}${PREFIX}/share/man/man1/

.include <bsd.port.mk>
