PORTNAME=	alsa-lib
PORTVERSION=	1.2.16.1
DISTVERSIONSUFFIX=	-1.el9
CATEGORIES=	audio linux
PKGNAMESUFFIX=	-devel

MAINTAINER=	emulation@FreeBSD.org
COMMENT=	Advanced Linux Sound Architecture headers (Rocky Linux ${LINUX_DIST_VER})
WWW=		https://www.alsa-project.org/

LICENSE=	LGPL21+

USES=		cpe linux:rl9
USE_LINUX=	alsalib
USE_LINUX_RPM=	yes
CPE_VENDOR=	alsa-project
CPE_TARGET_SW=	linux
WANT_LINUX32=	yes

LIB_DISTNAMES=	${PORTNAME}${PKGNAMESUFFIX}-${DISTVERSIONFULL}

DOCSDIR=	${PREFIX}/usr/share/doc/${PORTNAME}${PKGNAMESUFFIX}
DESCR=		${PORTSDIR}/${PKGCATEGORY}/${PORTNAME}/pkg-descr

#OPTIONS_DEFINE=	DOCS

.include <bsd.port.mk>
