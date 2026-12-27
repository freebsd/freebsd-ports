PORTNAME=	xchm
PORTVERSION=	1.50
PORTREVISION=	0
CATEGORIES=	deskutils

MAINTAINER=	dinoex@FreeBSD.org
COMMENT=	Windows HTML Help (.chm) viewer for UNIX
WWW=		https://github.com/rzvncj/xCHM

LICENSE=	GPLv2+
LICENSE_FILE=	${WRKSRC}/COPYING

LIB_DEPENDS=	libchm.so:misc/chmlib \
		libmspack.so:archivers/libmspack

USES=		compiler:c++17-lang desktop-file-utils localbase autoreconf \
		gettext-tools
USE_GITHUB=	yes
GH_ACCOUNT=	rzvncj
GH_PROJECT=	xCHM
USE_WX=		3.2
WX_CONF_ARGS=	absolute
GNU_CONFIGURE=	yes
LDFLAGS+=	-lpthread

OPTIONS_DEFINE=	NLS
OPTIONS_SUB=	yes
NLS_USES=	gettext-runtime
NLS_CONFIGURE_ENABLE=	nls

.include <bsd.port.mk>
