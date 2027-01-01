PORTNAME=	ortp
DISTVERSION=	5.4.130
CATEGORIES=	net

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	Real-time Transport Protocol (RTP) library
WWW=		https://gitlab.linphone.org/BC/public/ortp

LICENSE=	AGPL-3.0-or-later GPL-2.0-or-later
LICENSE_COMB=	multi
LICENSE_FILE_AGPL-3.0-or-later=	${WRKSRC}/LICENSE.txt

LIB_DEPENDS=	libbctoolbox.so:net/bctoolbox

USES=		cmake compiler:c11 ssl
USE_GITLAB=	yes
GL_SITE=	https://gitlab.linphone.org/BC
GL_ACCOUNT=	public
USE_LDCONFIG=	yes

CMAKE_ON=	BUILD_SHARED_LIBS
CMAKE_OFF=	ENABLE_DOC ENABLE_UNIT_TESTS

LDFLAGS+=	-lpthread

PORTSCOUT=	ignore:1

post-install:
	${RM} -r ${STAGEDIR}${PREFIX}/share/doc/${DISTNAME}

.include <bsd.port.mk>
