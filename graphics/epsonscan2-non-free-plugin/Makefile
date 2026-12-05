PORTNAME=	epsonscan2-non-free-plugin
DISTVERSION=	6.7.94.0
CATEGORIES=	graphics
MASTER_SITES=	# manual download required
DISTNAME=		${EPSONSCAN2}-bundle-${DISTVERSION}
DISTFILES_amd64=	${DISTNAME}.${DIST_SUFX}${EXTRACT_SUFX}:amd64
DISTFILES_armv7=	${DISTNAME}.${DIST_SUFX}${EXTRACT_SUFX}:armv7

MAINTAINER=	ports@FreeBSD.org
COMMENT=	Epson Scan 2 network interface non-free-plugin
WWW=		https://support.epson.net/linux/en/epsonscan2.php

LICENSE=	EPSON
LICENSE_NAME=	EPSON END USER SOFTWARE LICENSE AGREEMENT
LICENSE_FILE=	${WRKDIR}/usr/share/doc/${PORTNAME}-${EPSON_VERSION}-1/COPYING.EPSON
LICENSE_PERMS=	no-dist-mirror no-dist-sell no-pkg-mirror no-pkg-sell
LEGAL_TEXT=	License does not permit public sharing or revenue earning, and restricts exports

ONLY_FOR_ARCHS=	amd64 armv7

RUN_DEPENDS=	epsonscan2:graphics/epsonscan2 \
		linux_libusb-${LINUX_DEFAULT}>=13.1.0:devel/linux_libusb@${LINUX_DEFAULT}

USES=		linux
USE_LDCONFIG=	${LINUXBASE}/usr/${LINUX_LIB}/epsonscan2-obr \
		${LINUXBASE}/usr/${LINUX_LIB}/epsonscan2/libexec \
		${LINUXBASE}/usr/${LINUX_LIB}/epsonscan2/non-free-exec

EPSON_VERSION=	1.0.0.7
EPSONSCAN2=	${PORTNAME:S,-non-free-plugin,,}

LINUX_WRAPPERS=	ddeplugin \
		dtrplugin \
		es2intif \
		es2netif \
		fitplugin \
		pdfplugin

NO_BUILD=	true

SUB_FILES=	pkg-message

PLIST_SUB+=	LINUX_LIB=${LINUX_LIB}

_DISTFILE=	${DISTFILES:C/:[a-z0-9]+$//}

.if !exists(${DISTDIR}/${_DISTFILE})
IGNORE= may not be automatically fetched due to licensing restrictions. Please visit https://download-center.epson.com to accept the EULA, download ${_DISTFILE}, and place it in ${DISTDIR}
.endif

.include <bsd.port.pre.mk>

.if ${ARCH} == amd64
DIST_FMT=		deb
DIST_SUFX=		x86_64.${DIST_FMT}
LINUX_ARCH=		${ARCH}
LINUX_FMT=		deb
LINUX_LIB=		lib/x86_64-linux-gnu
.elif ${ARCH} == armv7
DIST_FMT=		deb
DIST_SUFX=		armv7l.${DIST_FMT}
LINUX_ARCH=		armhf
LINUX_FMT=		deb
LINUX_LIB=		lib/arm-linux-gnueabihf
.endif

# The plugin .deb is an ar archive, so extracting it directly leaves the ar
# members in WRKDIR instead of the data tree. Unpack data.tar.xz from it.
post-extract:
		cd ${WRKDIR}; ${TAR} xf ${DISTNAME}.${DIST_SUFX}/plugins/${PORTNAME}_${EPSON_VERSION}-1_${LINUX_ARCH}.${DIST_FMT} data.tar.xz && ${RM} -r ${DISTNAME}.${DIST_SUFX}
		cd ${WRKDIR}; ${TAR} xf data.tar.xz && ${RM} data.tar.xz

do-install:
		${MKDIR} ${STAGEDIR}${LINUXBASE}
		cd ${WRKDIR}/usr; ${COPYTREE_SHARE} . ${STAGEDIR}${LINUXBASE}/usr "! -path *-ocr* -a ! -path *.build-id*"
		cd ${WRKDIR}/usr/${LINUX_LIB}/${EPSONSCAN2}/non-free-exec; ${INSTALL_KLD} ${LINUX_WRAPPERS} ${STAGEDIR}${LINUXBASE}/usr/${LINUX_LIB}/${EPSONSCAN2}/non-free-exec && \
		    ${CHMOD} 755 ${STAGEDIR}/${LINUXBASE}/usr/${LINUX_LIB}/${EPSONSCAN2}/non-free-exec/*.so
		${MKDIR} ${STAGEDIR}${PREFIX}/lib/${EPSONSCAN2}/non-free-exec
.for wrapper in ${LINUX_WRAPPERS}
		cd ${WRKDIR}; \
			${SED} -e 's|%%LINUXBASE%%|${LINUXBASE}|g' -e 's|%%LINUX_LIB%%|${LINUX_LIB}|g' ${FILESDIR}/plugintemplate.in > ${wrapper} && \
			${INSTALL_SCRIPT} ${wrapper} ${STAGEDIR}${PREFIX}/lib/${EPSONSCAN2}/non-free-exec
.endfor
		cd ${WRKDIR}/usr/share/doc/${PORTNAME}-${EPSON_VERSION}-1; ${CP} -pr . ${STAGEDIR}${DOCSDIR}

.include <bsd.port.post.mk>
