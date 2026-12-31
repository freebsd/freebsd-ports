PORTNAME=	fuse3-libs
PORTVERSION=	3.10.2
DISTVERSIONSUFFIX=	-9.el9
CATEGORIES=	filesystems linux

MAINTAINER=	bms@FreeBSD.org
COMMENT=	FUSE library version 3 for Rocky Linux ${LINUX_DIST_VER}
WWW=		https://github.com/libfuse/libfuse/wiki/Filesystems

LICENSE=	LGPL21
LICENSE_FILE=	${WRKSRC}/usr/share/licenses/fuse3-libs/LGPL2.txt

ONLY_FOR_ARCHS=	amd64

USES=		linux:rl9
USE_LDCONFIG=	yes
USE_LINUX_RPM=	yes

SRC_DISTFILES=
# MASTER_SITE_SUBDIR+= 9/AppStream/source/tree/Packages/:SOURCE

DESCR=		${PORTSDIR}/${PKGCATEGORY}/fusefs-libs3/pkg-descr

PLIST_FILES=	usr/lib64/libfuse3.so.${PORTVERSION} \
		usr/lib64/libfuse3.so.3 \
		usr/share/licenses/fuse3-libs/LGPL2.txt

.include <bsd.port.mk>
