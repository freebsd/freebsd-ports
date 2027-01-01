PORTNAME=	bctoolbox
DISTVERSION=	5.4.130
CATEGORIES=	net

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	Belledonne Communications utility library
WWW=		https://gitlab.linphone.org/BC/public/bctoolbox

LICENSE=	GPL-3.0-or-later AGPL-3.0-or-later
LICENSE_COMB=	multi
LICENSE_FILE_GPL-3.0-or-later=	${WRKSRC}/LICENSE.txt

LIB_DEPENDS=	libbcunit.so:devel/bcunit

USES=		cmake compiler:c++17-lang ssl
USE_GITLAB=	yes
GL_SITE=	https://gitlab.linphone.org/BC
GL_ACCOUNT=	public
USE_LDCONFIG=	yes

CMAKE_ARGS=	-DENABLE_STATIC=NO -DENABLE_STRICT=NO \
		-DCMAKE_PREFIX_PATH=${LOCALBASE} \
		-DCMAKE_SKIP_INSTALL_RPATH=ON \
		-DENABLE_MBEDTLS=OFF -DENABLE_OPENSSL=ON
CMAKE_ON=	BUILD_SHARED_LIBS
CMAKE_OFF=	ENABLE_UNIT_TESTS

CFLAGS+=	-DHAVE_ARC4RANDOM
LDFLAGS+=	-lpthread

PORTSCOUT=	ignore:1

post-patch:
	@${REINPLACE_CMD} '/clock_gettime/d' ${WRKSRC}/CMakeLists.txt

.include <bsd.port.mk>
