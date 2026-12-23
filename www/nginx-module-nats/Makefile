PORTNAME=	nginx-module-nats
DISTVERSIONPREFIX=	v
DISTVERSION=	0.1.3
CATEGORIES=	www

MAINTAINER=	joneum@FreeBSD.org
COMMENT=	Sources of the NATS client module for the NGINX ports
WWW=		https://github.com/sysadmin-labs/nginx-nats-module

LICENSE=	APACHE20
LICENSE_FILE=	${WRKSRC}/LICENSE

USE_GITHUB=	yes
GH_ACCOUNT=	sysadmin-labs
GH_PROJECT=	nginx-nats-module

NO_ARCH=	yes
NO_BUILD=	yes

SUB_FILES=	pkg-message

_MODDIR=	share/nginx/modules/${PORTNAME}
MODULESDIR=	${PREFIX}/${_MODDIR}

_MODFILES=	src/ngx_nats.c src/ngx_nats.h \
		src/ngx_nats_comm.c src/ngx_nats_comm.h \
		src/ngx_nats_json.c src/ngx_nats_json.h \
		src/ngx_nats_protocol.c src/ngx_nats_protocol.h

PLIST_FILES=	${_MODDIR}/config \
		${_MODFILES:S,^,${_MODDIR}/,}

do-install:
	@${MKDIR} ${STAGEDIR}${MODULESDIR}/src
	${INSTALL_DATA} ${WRKSRC}/config ${STAGEDIR}${MODULESDIR}
	${INSTALL_DATA} ${_MODFILES:S,^,${WRKSRC}/,} ${STAGEDIR}${MODULESDIR}/src

.include <bsd.port.mk>
