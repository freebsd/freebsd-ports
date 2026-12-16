PORTNAME=	nginx-module-upload-progress
DISTVERSIONPREFIX=	v
DISTVERSION=	0.9.4
CATEGORIES=	www

MAINTAINER=	joneum@FreeBSD.org
COMMENT=	Sources of the uploadprogress module for the NGINX ports
WWW=		https://github.com/masterzen/nginx-upload-progress-module

LICENSE=	BSD2CLAUSE
LICENSE_FILE=	${WRKSRC}/LICENSE

USE_GITHUB=	yes
GH_ACCOUNT=	masterzen
GH_PROJECT=	nginx-upload-progress-module

NO_ARCH=	yes
NO_BUILD=	yes

SUB_FILES=	pkg-message

_MODDIR=	share/nginx/modules/${PORTNAME}
MODULESDIR=	${PREFIX}/${_MODDIR}

PLIST_FILES=	${_MODDIR}/config \
		${_MODDIR}/ngx_http_uploadprogress_module.c

do-install:
	@${MKDIR} ${STAGEDIR}${MODULESDIR}
	${INSTALL_DATA} ${WRKSRC}/config \
		${WRKSRC}/ngx_http_uploadprogress_module.c \
		${STAGEDIR}${MODULESDIR}

.include <bsd.port.mk>
