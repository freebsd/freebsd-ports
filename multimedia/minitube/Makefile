PORTNAME=	minitube
DISTVERSION=	4.0
CATEGORIES=	multimedia www

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	TV-like client for YouTube
WWW=		https://flavio.tordini.org/minitube

LICENSE=	GPLv3+
LICENSE_FILE=	${WRKSRC}/COPYING

LIB_DEPENDS=	libmpv.so:multimedia/mpv

USES=		compiler:c++17-lang gl qmake qt:6
USE_GITHUB=	yes
GH_ACCOUNT=	flaviotordini
GH_TUPLE=	\
		flaviotordini:http:e7689c1:http/lib/http \
		flaviotordini:idle:c263708:idle/lib/idle \
		flaviotordini:js:831f6e9:js/lib/js \
		flaviotordini:media:a73d2bf:media/lib/media \
		flaviotordini:promises:6efb6d1:promises/lib/promises \
		flaviotordini:qt-reusable-widgets:197e874:qtreusablewidgets/lib/qt-reusable-widgets \
		itay-grudev:SingleApplication:494772e:singleapplication/lib/singleapplication \
		flaviotordini:updater:081df10:updater/lib/updater \
		flaviotordini:yt:19b6726:yt/lib/yt

USE_GL=		gl
USE_QT=		base declarative imageformats:run sqldriver-sqlite:run

QMAKE_ARGS=	QMAKE_LRELEASE=${LRELEASE} \
		DEFINES+=APP_GOOGLE_API_KEY="${MINITUBE_GOOGLE_API_KEY}"

OPTIONS_DEFINE=	NLS
OPTIONS_SUB=	yes
NLS_USE=	QT=tools:build

post-patch:
# Remove BOM
	@${REINPLACE_CMD} -e '1 s|^.*/|/|g' \
		${WRKSRC}/src/aggregatevideosource.cpp

post-patch-NLS-off:
	@${REINPLACE_CMD} -e '/include(locale\/locale.pri)/d' ${WRKSRC}/minitube.pro

.include <bsd.port.mk>
