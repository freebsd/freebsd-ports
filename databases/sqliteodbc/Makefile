PORTNAME=	sqliteodbc
PORTVERSION=	0.99991
PORTREVISION=	2
CATEGORIES=	databases
MASTER_SITES=	http://www.ch-werner.de/sqliteodbc/

MAINTAINER=	ports@FreeBSD.org
COMMENT=	ODBC driver for SQLite 3
WWW=		http://www.ch-werner.de/sqliteodbc/

LICENSE=	SQLITEODBC
LICENSE_NAME=	sqliteodbc own licensing terms (BSD style)
LICENSE_FILE=	${WRKSRC}/license.terms
LICENSE_PERMS=	dist-mirror dist-sell pkg-mirror pkg-sell auto-accept

LIB_DEPENDS=	libodbc.so:databases/unixODBC \
		libxml2.so:textproc/libxml2

USES=		cpe libtool sqlite:3
CPE_VENDOR=	sqliteodbc_project
USE_LDCONFIG=	yes

GNU_CONFIGURE=	yes
CONFIGURE_ARGS=	--without-sqlite4 \
		--with-sqlite3=${LOCALBASE} \
		--with-sqlite=/tmp

PLIST_SUB=	VER="${PORTVERSION}" SQLITE3=""

post-build:
	@${STRIP_CMD} ${WRKSRC}/.libs/libsqlite*${PORTVERSION}.so

.include <bsd.port.mk>
