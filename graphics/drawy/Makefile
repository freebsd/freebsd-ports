PORTNAME=	drawy
PORTVERSION=	1.1.0
CATEGORIES=	graphics kde
MASTER_SITES=	KDE/stable/drawy/${PORTVERSION}

MAINTAINER=	kde@FreeBSD.org
COMMENT=	Infinite whiteboard application
WWW=		https://apps.kde.org/drawy/

LIB_DEPENDS=	libzstd.so:archivers/zstd

USES=		cmake desktop-file-utils gettext-tools kde:6 \
		pkgconfig qt:6 shared-mime-info tar:xz

USE_KDE=	config configwidgets coreaddons crash \
		i18n iconthemes sonnet syntaxhighlighting \
		widgetsaddons xmlgui \
		ecm:build
USE_QT=		base declarative:build
USE_LDCONFIG=	yes

DOCSDIR=	${PREFIX}/share/doc
PORTDOCS=	HTML/*
PLIST_SUB=	SHLIB_VER=1.0.43

OPTIONS_DEFINE=	DOCS
DOCS_USE=	KDE=doctools:build

.include <bsd.port.mk>
