PORTNAME=	faac
DISTVERSIONPREFIX=	${PORTNAME}-
DISTVERSION=	3.0.1
CATEGORIES=	audio

MAINTAINER=	multimedia@FreeBSD.org
COMMENT=	MPEG-2 and MPEG-4 AAC audio encoder
WWW=		https://github.com/FreewareAdvancedAudio/faac

LICENSE=	LGPL-2.1-or-later
LICENSE_FILE=	${WRKSRC}/COPYING

USES=		compiler:c11 meson python:test
USE_LDCONFIG=	yes

USE_GITHUB=	yes
GH_ACCOUNT=	FreewareAdvancedAudio

INSTALL_TARGET=	install-strip

# Only needed for tests (particularly tests/check_symbol_collisions.py).
BINARY_ALIAS=	python3=${PYTHON_CMD}

.include <bsd.port.mk>
