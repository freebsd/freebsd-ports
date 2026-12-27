PORTNAME=	toml-f
DISTVERSION=	0.5.2
PORTREVISION=	1
CATEGORIES=	textproc
MASTER_SITES=	https://github.com/${PORTNAME}/${PORTNAME}/releases/download/v${DISTVERSION}/

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	TOML parser for data serialization and deserialization in Fortran
WWW=		https://toml-f.github.io/toml-f/ \
		https://github.com/toml-f/toml-f

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE-MIT

USES=		cmake:testing fortran tar:xz
USE_LDCONFIG=	yes

CMAKE_ARGS=	-Dtoml-f-dependency-method=subproject
CMAKE_ON=	BUILD_SHARED_LIBS
CMAKE_TESTING_ON=	BUILD_TESTING

# tests as of 0.5.2: 100% tests passed, 0 tests failed out of 6

.include <bsd.port.mk>
