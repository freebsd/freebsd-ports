PORTNAME=	qtqr
DISTVERSION=	2.1
PORTREVISION=	5
CATEGORIES=	graphics python
MASTER_SITES=	https://launchpad.net/qr-tools/2.0/${PORTVERSION}/+download/ \
		LOCAL/ehaupt
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}
DISTFILES=	${PORTNAME}_${PORTVERSION}-0~47~ubuntu24.04.1${EXTRACT_SUFX}
PATCH_SITES=	https://salsa.debian.org/debian/qr-tools/-/raw/720ac344ccbc32a042b5a46dbfd3cd0a65a9a461/debian/patches/
PATCHFILES=	fix-961503.patch:-p1 \
		Port-from-PyQt5-to-PyQt6.patch:-p1

MAINTAINER=	ehaupt@FreeBSD.org
COMMENT=	GUI that makes it easy to create and decode QR codes
WWW=		https://launchpad.net/qr-tools

LICENSE=	GPL-3.0-only
LICENSE_FILE=	${WRKSRC}/LICENCE

BUILD_DEPENDS=	${PY_SETUPTOOLS} \
		${PYTHON_PKGNAMEPREFIX}wheel>0:devel/py-wheel@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}numpy>=0:math/py-numpy@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pillow>0:graphics/py-pillow@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}zbar-py>=1.0.4:graphics/py-zbar-py@${PY_FLAVOR}

USES=		desktop-file-utils pyqt:6 python shebangfix
USE_PYQT=	pyqt6:run
USE_PYTHON=	autoplist pep517

SHEBANG_FILES=	qtqr.py

OPTIONS_DEFINE=	EXAMPLES

post-patch:
	@${REINPLACE_CMD} -e 's|name="qrtools"|name="${PORTNAME}"|' \
		${WRKSRC}/setup.py

post-install:
	${INSTALL_SCRIPT} ${WRKSRC}/qtqr.py \
		${STAGEDIR}${PREFIX}/bin/qtqr
	${INSTALL_DATA} ${WRKSRC}/icon.png \
		${STAGEDIR}${PREFIX}/share/pixmaps/qtqr.png
	${INSTALL_DATA} ${WRKSRC}/debian/qtqr.desktop \
		${STAGEDIR}${DESKTOPDIR}
	${MKDIR} ${STAGEDIR}${PREFIX}/share/qt6/translations
	${INSTALL_DATA} ${WRKSRC}/*.qm \
		${STAGEDIR}${PREFIX}/share/qt6/translations

post-install-EXAMPLES-on:
	${MKDIR} ${STAGEDIR}${EXAMPLESDIR}
	${INSTALL_DATA} ${WRKSRC}/samples/* \
		${STAGEDIR}${EXAMPLESDIR}

.include <bsd.port.mk>
