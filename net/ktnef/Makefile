PORTNAME=	ktnef
DISTVERSION=	${KDE_APPLICATIONS_VERSION}
CATEGORIES=	net kde kde-applications

MAINTAINER=	kde@FreeBSD.org
COMMENT=	KDE API for the handling of TNEF data
WWW=		https://invent.kde.org/pim/ktnef

LICENSE=	LGPL21

USES=		cmake gettext-tools kde:6 qt:6 tar:xz
USE_KDE=	calendarcore contacts i18n \
		ecm:build
USE_QT=		base
USE_LDCONFIG=	yes

DESCR=		${.CURDIR:H:H}/deskutils/kdepim/pkg-descr

.include <bsd.port.mk>
