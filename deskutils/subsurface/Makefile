PORTNAME=	subsurface
DISTVERSION=	6.0.5854
CATEGORIES=	deskutils

MAINTAINER=	ehaupt@FreeBSD.org
COMMENT=	Manage and display dive computer data
WWW=		https://subsurface-divelog.org/

LICENSE=	GPLv2
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	bash:shells/bash \
		libdc>=6.0.5854:comms/libdc
LIB_DEPENDS=	libcurl.so:ftp/curl \
		libdivecomputer.so:comms/libdc \
		libgit2.so:devel/libgit2 \
		libmtp.so:multimedia/libmtp \
		libraw_r.so:graphics/libraw \
		libssh2.so:security/libssh2 \
		libxkbcommon.so:x11/libxkbcommon \
		libzip.so:archivers/libzip

USES=		cmake:noninja compiler:c++20-lang gl gmake gnome pkgconfig \
		qmake:no_configure,no_env qt:6 shebangfix sqlite ssl
USE_GITHUB=	yes
GH_TAGNAME=	ad0094b7557d39e4b2ce0ae0082dfc32f812e6ad
GH_TUPLE=	subsurface:googlemaps:5da48f37eae976f12b59a3823a5c59af405708be:maps/googlemaps
USE_GL=		gl
USE_GNOME=	libxml2 libxslt
USE_QT=		5compat base connectivity declarative location positioning svg \
		tools:build

SHEBANG_FILES=	scripts/get-version.sh

CMAKE_ARGS=	-DQT_DIR:PATH=${LOCALBASE}/lib/cmake/Qt6
CMAKE_ON=	BUILD_WITH_QT6 LIBDC_FROM_PKGCONFIG LIBGIT2_DYNAMIC NO_PRINTING \
		NO_USERMANUAL

# Supply the same inputs as upstream CI so version generation stays offline.
post-patch:
	${ECHO_CMD} ${DISTVERSION:E} > ${WRKSRC}/latest-subsurface-buildnumber
	${ECHO_CMD} CICD-release > ${WRKSRC}/latest-subsurface-buildnumber-extension
	${ECHO_CMD} 2026-11-29 > ${WRKSRC}/.gitdate
	${REINPLACE_CMD} -e 's|^prefix="/usr"|prefix="${PREFIX}"|' ${WRKSRC}/subsurface.debug

pre-configure:
	(cd ${WRKSRC}/googlemaps && ${SETENV} ${QMAKE_ENV} ${QMAKE} ${QMAKE_ARGS} \
		"QT+=core-private gui-private qml-private quick-private" googlemaps.pro)

pre-build:
	(cd ${WRKSRC}/googlemaps && ${DO_MAKE_BUILD} all)

pre-install:
	(cd ${WRKSRC}/googlemaps && ${SETENV} ${MAKE_ENV} ${MAKE_CMD} INSTALL_ROOT=${STAGEDIR} install)

.include <bsd.port.mk>
