PORTNAME=	autokey
DISTVERSIONPREFIX=	v
DISTVERSION=	0.96.0
CATEGORIES=	deskutils python
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	daniel@shafer.cc
COMMENT=	Desktop automation utility for FreeBSD and X11
WWW=		https://github.com/autokey/autokey

LICENSE=	GPLv3
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}setuptools>=0:devel/py-setuptools@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}wheel>=0:devel/py-wheel@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}dbus>0:devel/py-dbus@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}packaging>0:devel/py-packaging@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pyinotify>0:devel/py-pyinotify@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}python-xlib>0:x11-toolkits/py-python-xlib@${PY_FLAVOR} \
		wmctrl:x11/wmctrl-fork

USES=		cpe python shebangfix
CPE_VENDOR=	${PORTNAME}_project
USE_GITHUB=	yes
USE_PYTHON=	concurrent pep517

NO_ARCH=		yes
OPTIONS_DEFAULT=	GTK3

OPTIONS_MULTI=		GUI
OPTIONS_MULTI_GUI=	GTK3 QT5
OPTIONS_SUB=		yes

GTK3_RUN_DEPENDS=	libappindicator>0:devel/libappindicator \
			zenity:x11/zenity
GTK3_USES=		gnome
GTK3_USE=		GNOME=gtk30,gtksourceview3,pygobject3

QT5_RUN_DEPENDS=	kdialog:sysutils/kdialog
QT5_USES=		pyqt:5
QT5_USE=		PYQT=pyqt5,qscintilla2,sip

post-install: # dist-info contents differ between setuptools versions (licenses/ subdirectory)
	@cd ${STAGEDIR}${PREFIX} && ${FIND} ${PYTHON_SITELIBDIR:S|^${PREFIX}/||}/*.dist-info \
		-type f >> ${TMPPLIST}

# setup.py installs both gtk and qt files no matter what, need to clean that up.
post-install-GTK3-off:
	@${RM} ${STAGEDIR}${PREFIX}/share/applications/autokey-gtk.desktop
	@${RM} ${STAGEDIR}${PREFIX}/bin/autokey-gtk
	@${RM} ${STAGEDIR}${PREFIX}/share/man/man1/autokey-gtk.1
	@${RM} -r ${STAGEDIR}${PYTHON_SITELIBDIR}/${PORTNAME}/gtkui

post-install-QT5-on: # newer setuptools installs this stub on its own, older versions don't
	${INSTALL_DATA} ${WRKSRC}/lib/autokey/qtui/compiled_resources.pyi \
		${STAGEDIR}${PYTHON_SITELIBDIR}/${PORTNAME}/qtui

post-install-QT5-off:
	@${RM} ${STAGEDIR}${PREFIX}/share/applications/autokey-qt.desktop
	@${RM} ${STAGEDIR}${PREFIX}/bin/autokey-qt
	@${RM} ${STAGEDIR}${PREFIX}/share/man/man1/autokey-qt.1
	@${RM} -r ${STAGEDIR}${PYTHON_SITELIBDIR}/${PORTNAME}/qtui

.include <bsd.port.mk>
