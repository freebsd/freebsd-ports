PORTNAME=	qsstv
PORTVERSION=	10.2
CATEGORIES=	comms hamradio

MAINTAINER=	hamradio@FreeBSD.org
COMMENT=	Amateur Radio SSTV/FAX reception program for unix
WWW=		https://hamradio.my/qsstv-experimental-sstv-hamdrm-modern-fork/

LICENSE=	GPLv3

LIB_DEPENDS=	libfftw3.so:math/fftw3 \
		libfftw3f.so:math/fftw3-float \
		libhamlib.so:comms/hamlib \
		libopenjp2.so:graphics/openjpeg

USES=		cmake compiler:c++11-lang gl desktop-file-utils \
		pkgconfig qmake:outsource qt:6
USE_GL=		opengl
USE_QT=		base multimedia serialport svg
USE_GITHUB=	yes
GH_ACCOUNT=	jbdubbs
GH_PROJECT=	QSSTV-Experimental
GH_TAGNAME=	10.2

CMAKE_SOURCE_PATH=	${WRKSRC}/src
CMAKE_INSTALL_PREFIX=	${STAGEDIR}${PREFIX}

OPTIONS_DEFINE=	DOCS
PORTDOCS=	*

post-install:
	@${LN} -sf qsstv-experimental ${STAGEDIR}${PREFIX}/bin/qsstv
.include <bsd.port.mk>
