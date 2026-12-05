PORTNAME=	epsonscan2
DISTVERSION=	6.7.94.0
CATEGORIES=	graphics
MASTER_SITES=	# manual download required
DISTNAME=	${PORTNAME}-${DISTVERSION}-1.src

MAINTAINER=	ports@FreeBSD.org
COMMENT=	Epson Scan 2 scanner driver
WWW=		https://download.ebz.epson.net/man/linux/epsonscan2_e.html

LICENSE=	GPLv3
LICENSE_FILE=	${WRKSRC}/COPYING

BUILD_DEPENDS=	boost-libs>=1.36.0:devel/boost-libs \
		sane-config:graphics/sane-backends
LIB_DEPENDS=	libpng.so:graphics/png \
		libtiff.so:graphics/tiff

USES=		cmake compiler:c++17-lang dos2unix jpeg localbase qt:6 xorg
DOS2UNIX_REGEX=	.*\.(c|cpp|h|hpp|json|txt)$$
USE_LDCONFIG=	${PREFIX}/lib/epsonscan2
USE_QT=		base
USE_XORG=	x11 xau xcb xdmcp

EPSON_VERSION=	1.0.0.0

CMAKE_ARGS=	-DCMAKE_POLICY_VERSION_MINIMUM=3.16

CONFIGURE_ENV+=	STAGEDIR=${STAGEDIR}

SUB_FILES=	pkg-message \
		Read_me.FreeBSD

WRKSRC=		${WRKDIR}/${PORTNAME}-${DISTVERSION}-1

OPTIONS_DEFINE=		AVAHI
OPTIONS_DEFAULT=	AVAHI
AVAHI_DESC=		Use avahi to find scanners
AVAHI_RUN_DEPENDS=	avahi-browse:net/avahi-app

.if !exists(${DISTDIR}/${DISTFILES})
IGNORE=	may not be automatically fetched due to licensing restrictions. Please visit https://download-center.epson.com to accept the EULA, download ${DISTFILES}, and place it in ${DISTDIR}
.endif

pre-configure:
		${RM} ${WRKSRC}/CMakeCache.txt

post-install:
		${RM} -rf ${STAGEDIR}${DOCSDIR}
		${MV} ${STAGEDIR}${DOCSDIR}-${EPSON_VERSION}-1 ${STAGEDIR}${DOCSDIR}
		${INSTALL_DATA} ${WRKDIR}/Read_me.FreeBSD ${STAGEDIR}${PREFIX}/lib/epsonscan2

.include <bsd.port.mk>
