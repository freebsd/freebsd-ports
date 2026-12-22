PORTNAME=	wavelib
DISTVERSION=	g20261222
CATEGORIES=	math

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Wavelet Transform (DWT, SWT and MODWT)
WWW=		https://github.com/rafat/wavelib

LICENSE=	BSD3CLAUSE
LICENSE_FILE=	${WRKSRC}/COPYRIGHT

USES=		cmake dos2unix
DOS2UNIX_FILES=	auxiliary/CMakeLists.txt
USE_GITHUB=	yes
GH_ACCOUNT=	rafat
GH_TAGNAME=	47adc9d8606d537b5e79da198dd9319f876d0147
USE_LDCONFIG=	yes

CMAKE_OFF=	BUILD_UT
CMAKE_ARGS=	-DCMAKE_POLICY_VERSION_MINIMUM=3.5 # CMake 4.5 compatibility, see https://github.com/rafat/wavelib/issues/41

.include <bsd.port.mk>
