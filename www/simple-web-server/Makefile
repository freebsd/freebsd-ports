PORTNAME=	simple-web-server
DISTVERSIONPREFIX=	v
DISTVERSION=	3.1.1-20250913
CATEGORIES=	www devel

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	HTTP and HTTPS server and client library
WWW=		https://gitlab.com/eidheim/Simple-Web-Server

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	asio>0:net/asio \
		boost-libs>0:devel/boost-libs

USES=		cmake compiler:c++11-lang
USE_GITLAB=	yes
GL_ACCOUNT=	eidheim
GL_PROJECT=	Simple-Web-Server
GL_TAGNAME=	546895a93a29062bb178367b46c7afb72da9881e

CMAKE_ON=	USE_STANDALONE_ASIO

NO_ARCH=	yes
NO_BUILD=	yes

do-test: # one testcase is known to fail: https://gitlab.com/eidheim/Simple-Web-Server/-/issues/294
	@cd ${BUILD_WRKSRC} && \
		${SETENV} ${CONFIGURE_ENV} ${CMAKE_BIN} ${CMAKE_ARGS} -DBUILD_TESTING:BOOL=ON ${CMAKE_SOURCE_PATH} && \
		${SETENV} ${MAKE_ENV} ${MAKE_CMD} ${MAKE_ARGS} ${ALL_TARGET} && \
		${SETENV} ${MAKE_ENV} ${MAKE_CMD} ${MAKE_ARGS} test

.include <bsd.port.mk>
