PORTNAME=	pulsectl
DISTVERSION=	24.12.0
PORTREVISION=	1
CATEGORIES=	audio python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	tagattie@FreeBSD.org
COMMENT=	Python high-level interface and ctypes-based bindings for PulseAudio
WWW=		https://pypi.python.org/pypi/pulsectl \
		https://github.com/mk-fg/python-pulse-control

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/COPYING

LIB_DEPENDS=	libpulse.so:audio/pulseaudio

USES=		python
USE_PYTHON=	autoplist distutils

NO_ARCH=	yes

.include <bsd.port.mk>
