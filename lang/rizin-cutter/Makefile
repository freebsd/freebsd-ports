PORTNAME=	cutter
PORTVERSION=	2.5.0
DISTVERSIONPREFIX=v
CATEGORIES=	lang devel
PKGNAMEPREFIX=	rizin-

MAINTAINER=	arrowd@FreeBSD.org
COMMENT=	Free and Open Source Reverse Engineering Platform
WWW=		https://cutter.re/

LICENSE=	GPL-3.0-only
LICENSE_FILE=	${WRKSRC}/COPYING

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}pyaml>=23.5.9:textproc/py-pyaml@${PY_FLAVOR}
LIB_DEPENDS=	librz_core.so:lang/rizin \
		libgvc.so:graphics/graphviz

USES=		cmake desktop-file-utils pkgconfig python:env qt:6

USE_GITHUB=	yes
GH_ACCOUNT=	rizinorg
GH_TUPLE=	rizinorg:cutter-translations:fa68a9fec31ad8b4a3bf8aab19de9c63d739c39e:translations/src/translations

USE_QT=		5compat base svg tools

CMAKE_ARGS=	-DCUTTER_USE_BUNDLED_RIZIN=OFF -DCUTTER_QT6=ON

.include <bsd.port.mk>
