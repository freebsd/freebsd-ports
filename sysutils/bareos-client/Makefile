PORTNAME=	bareos

PKGNAMESUFFIX=	-client

COMMENT=	Backup archiving recovery open sourced (client)

CONFLICTS=	bareos23-client bareos24-client bareos25-client

USE_CXXSTD=	c++20

WITH_CLIENT_ONLY=yes
USE_RC_SUBR=	bareos-fd

PLIST=		${PKGDIR}/pkg-plist.client
MASTERDIR=	${.CURDIR}/../../sysutils/bareos-server

OPTIONS_DEFINE=	NLS PYTHON SCSICRYPTO

.include "${MASTERDIR}/Makefile"
