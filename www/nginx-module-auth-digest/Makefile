PORTNAME=	nginx-module-auth-digest
DISTVERSIONPREFIX=	v
DISTVERSION=	1.1.0
CATEGORIES=	www

MAINTAINER=	joneum@FreeBSD.org
COMMENT=	Sources of the HTTP digest auth module for the NGINX ports
WWW=		https://github.com/sysadmin-labs/nginx-http-auth-digest

LICENSE=	BSD2CLAUSE
LICENSE_FILE=	${WRKSRC}/LICENSE

USE_GITHUB=	yes
GH_ACCOUNT=	sysadmin-labs
GH_PROJECT=	nginx-http-auth-digest

NO_ARCH=	yes
NO_BUILD=	yes

SUB_FILES=	pkg-message

_MODDIR=	share/nginx/modules/${PORTNAME}
MODULESDIR=	${PREFIX}/${_MODDIR}

_MODFILES=	src/ngx_http_auth_digest_module.c \
		src/ngx_http_auth_digest_module.h \
		src/ngx_http_auth_digest_sha256.c \
		src/ngx_http_auth_digest_sha256.h

PLIST_FILES=	${_MODDIR}/config \
		${_MODFILES:S,^,${_MODDIR}/,}

do-install:
	@${MKDIR} ${STAGEDIR}${MODULESDIR}/src
	${INSTALL_DATA} ${WRKSRC}/config ${STAGEDIR}${MODULESDIR}
	${INSTALL_DATA} ${_MODFILES:S,^,${WRKSRC}/,} ${STAGEDIR}${MODULESDIR}/src

.include <bsd.port.mk>
