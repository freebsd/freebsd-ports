PORTNAME=	iavf
PORTVERSION=	3.0.32
PORTEPOCH=	0
MASTER_SITES?=	https://downloadmirror.intel.com/786084/

MAINTAINER=	freebsd@intel.com
COMMENT=	40G and 100G FreeBSD Driver for Virtual Function for Intel NIC

BROKEN=	Fails to build

MASTERDIR=	${.CURDIR}/../intel-ixl-kmod
PATCHDIR=	${.CURDIR}/files
PKGDIR=		${.CURDIR}
DISTINFO_FILE=	${.CURDIR}/distinfo
WRKSRC_SUBDIR=
MANPAGENAME=	iavf
MANPAGELINKS=	if_iavf

STDARG_FILES=	iavf_lib.h iavf_iflib.h iavf_osdep.c iavf_legacy.h

.include "${MASTERDIR}/Makefile"
