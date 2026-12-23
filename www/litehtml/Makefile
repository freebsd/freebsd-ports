PORTNAME=	litehtml
DISTVERSIONPREFIX=	v
DISTVERSION=	0.10
CATEGORIES=	www devel

MAINTAINER=	bapt@FreeBSD.org
COMMENT=	Lightweight HTML/CSS rendering engine
WWW=		https://github.com/litehtml/litehtml

LICENSE=	BSD3CLAUSE
LICENSE_FILE=	${WRKSRC}/LICENSE

LIB_DEPENDS=	libgumbo.so:devel/gumbo

USES=		cmake compiler:c++17-lang pkgconfig
USE_GITHUB=	yes
USE_LDCONFIG=	yes

CMAKE_ON=	BUILD_SHARED_LIBS EXTERNAL_GUMBO
CMAKE_OFF=	LITEHTML_BUILD_TESTING

post-extract:
	@${RM} -r ${WRKSRC}/src/gumbo

.include <bsd.port.mk>
