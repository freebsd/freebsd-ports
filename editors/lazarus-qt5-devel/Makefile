PORTREVISION=	1

PKGNAMESUFFIX?=	-qt5-devel

COMMENT=	Portable Delphi-like IDE for the FreePascal compiler (Qt5 devel)

CONFLICTS=	lazarus-gtk2 lazarus-gtk2-devel lazarus-gtk3-devel lazarus-qt5 \
		lazarus-qt6 lazarus-qt6-devel

DEPRECATED=		Depends on unsupported Qt5, no consumers left
EXPIRATION_DATE=	2026-12-31

LIB_DEPENDS=	libQt5Pas.so:x11-toolkits/qt5pas

LCL_PLATFORM=	qt5

MASTERDIR=	${.CURDIR}/../../editors/lazarus-devel

.include "${MASTERDIR}/Makefile"
