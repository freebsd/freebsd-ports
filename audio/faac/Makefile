PORTNAME=	faac
DISTVERSIONPREFIX=	${PORTNAME}-
DISTVERSION=	3.1.1
CATEGORIES=	audio

MAINTAINER=	multimedia@FreeBSD.org
COMMENT=	MPEG-2/4 AAC audio encoder/decoder suite
WWW=		https://github.com/FreewareAdvancedAudio/faac

LICENSE=	LGPL-2.1-or-later
LICENSE_FILE=	${WRKSRC}/COPYING

USES=		compiler:c11 meson python:test
USE_GITHUB=	yes
GH_ACCOUNT=	FreewareAdvancedAudio
USE_LDCONFIG=	yes

# Only needed for tests
BINARY_ALIAS=	python3=${PYTHON_CMD}

.include <bsd.port.mk>
