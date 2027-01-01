PORTREVISION=	1

COMMENT=	Backup archiving recovery open sourced (traymonitor)

LIB_DEPENDS+=	libbareos.so:sysutils/bareos23-client

CONFLICTS=	bareos24-traymonitor bareos-traymonitor

USES=		desktop-file-utils gettext-runtime pkgconfig qt:6
USE_QT=		base:run declarative:build tools:build

CFLAGS+=	-Wno-unused-parameter

CONFLICTS=		bareos23-traymonitor-qt5

PKGNAMESUFFIX=	23-traymonitor-qt6

WITH_BAT=	yes

PLIST=		${.CURDIR}/pkg-plist
CFLAGS+=	-DMDB_DSYNC=O_SYNC -DMDB_USE_POSIX_SEM=1

MASTERDIR=	${.CURDIR}/../../sysutils/bareos23-server

CMAKE_ARGS+=		-Dtraymonitor=yes \
			-Dbat-qt6=yes \
			-Dbuild-dird=no \
			-Dbuild-stored=no \
			-Dclient-only=yes \
			-Dnls=ON

.include "${MASTERDIR}/Makefile"
