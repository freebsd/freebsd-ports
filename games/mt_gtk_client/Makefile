PORTNAME=	mt_gtk_client
PORTVERSION=	0.1.98
PORTREVISION=	16
CATEGORIES=	games
MASTER_SITES=	SAVANNAH/maitretarot

MAINTAINER=	thierry@FreeBSD.org
COMMENT=	GTK client for MaitreTarot, a Tarot card game
WWW=		https://www.nongnu.org/maitretarot/

LICENSE=	GPL-2.0-only
LICENSE_FILE=	${WRKSRC}/COPYING

LIB_DEPENDS=	libmt_client.so:games/libmt_client
RUN_DEPENDS=	${LOCALBASE}/share/cardpics/images/78.png:games/cardpics

GNU_CONFIGURE=	yes
CFLAGS+=	-fcommon
USES=		gettext gnome pkgconfig tar:bzip2
USE_GNOME=	glib20 gtk20 libxml2

.if !defined(WITHOUT_SERVER)
RUN_DEPENDS+=	${LOCALBASE}/bin/maitretarot_server:games/maitretarot
.endif
.if !defined(WITHOUT_IA)
RUN_DEPENDS+=	${LOCALBASE}/bin/mt_dolphin_ia:games/mt_dolphin_ia
.endif

.include <bsd.port.mk>
