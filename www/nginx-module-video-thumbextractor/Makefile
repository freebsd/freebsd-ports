PORTNAME=	nginx-module-video-thumbextractor
DISTVERSION=	1.0.0
CATEGORIES=	www

MAINTAINER=	joneum@FreeBSD.org
COMMENT=	Sources of the video_thumbextractor module for the NGINX ports
WWW=		https://github.com/wandenberg/nginx-video-thumbextractor-module

LICENSE=	GPLv3+
LICENSE_FILE=	${WRKSRC}/COPYING

USE_GITHUB=	yes
GH_ACCOUNT=	wandenberg
GH_PROJECT=	nginx-video-thumbextractor-module

NO_ARCH=	yes
NO_BUILD=	yes

SUB_FILES=	pkg-message

_MODDIR=	share/nginx/modules/${PORTNAME}
MODULESDIR=	${PREFIX}/${_MODDIR}

PLIST_FILES=	${_MODDIR}/config \
		${_MODDIR}/include/ngx_http_video_thumbextractor_module.h \
		${_MODDIR}/include/ngx_http_video_thumbextractor_module_ipc.h \
		${_MODDIR}/include/ngx_http_video_thumbextractor_module_utils.h \
		${_MODDIR}/src/ngx_http_video_thumbextractor_module.c \
		${_MODDIR}/src/ngx_http_video_thumbextractor_module_ipc.c \
		${_MODDIR}/src/ngx_http_video_thumbextractor_module_setup.c \
		${_MODDIR}/src/ngx_http_video_thumbextractor_module_utils.c

do-install:
	@${MKDIR} ${STAGEDIR}${MODULESDIR}/include \
		${STAGEDIR}${MODULESDIR}/src
	${INSTALL_DATA} ${WRKSRC}/config ${STAGEDIR}${MODULESDIR}
	${INSTALL_DATA} ${WRKSRC}/include/*.h ${STAGEDIR}${MODULESDIR}/include
	${INSTALL_DATA} ${WRKSRC}/src/*.c ${STAGEDIR}${MODULESDIR}/src

.include <bsd.port.mk>
