PORTNAME=	qr
DISTVERSIONPREFIX=	v
DISTVERSION=	2.1.0
CATEGORIES=	textproc graphics

MAINTAINER=	eduardo@FreeBSD.org
COMMENT=	Generate textual QR codes using terminal
WWW=		https://github.com/Y2Z/qr

LICENSE=	0BSD
LICENSE_FILE=	${WRKSRC}/LICENSE

TEST_DEPENDS=	${LOCALBASE}/share/fonts/freefont-ttf/FreeMono.ttf:x11-fonts/freefont-ttf \
		zbarimg:graphics/zbar

USES=		gmake magick:test python:build,test
USE_GITHUB=	yes
GH_ACCOUNT=	Y2Z

TEST_TARGET=	test

CFLAGS+=	-D__BSD_VISIBLE=1

BINARY_ALIAS=	python3=${PYTHON_CMD}

PLIST_FILES=	bin/${PORTNAME} \
		share/man/man1/${PORTNAME}.1.gz

post-install:
		${STRIP_CMD} ${STAGEDIR}${PREFIX}/bin/${PORTNAME}

.include <bsd.port.mk>
