PORTNAME=	libtool-ltdl
PORTVERSION=	2.4.2
DISTVERSIONSUFFIX=	-22.el7_3
CATEGORIES=	devel linux
SRC_DISTFILES=	${DISTNAME:S/-ltdl//}${SRC_SUFX}:SOURCE

MAINTAINER=	emulation@FreeBSD.org
COMMENT=	Runtime libraries for GNU libtool (Linux CentOS ${LINUX_DIST_VER})
WWW=		https://www.gnu.org/software/libtool/

LICENSE=	LGPL21+

USES=		cpe linux:c7
USE_LDCONFIG=	yes
USE_LINUX_RPM=	yes
CPE_VENDOR=	gnu
CPE_TARGET_SW=	linux

DESCR=		${.CURDIR}/../libltdl/pkg-descr

OPTIONS_DEFINE=	DOCS

.include <bsd.port.mk>
