PORTNAME=	fwupd
PORTREVISION=	1
DISTVERSION=	2.1.10
CATEGORIES=	sysutils

MAINTAINER=	decke@FreeBSD.org
COMMENT=	Update firmware automatically, safely, and reliably

LICENSE=	LGPL21

BUILD_DEPENDS=	blkid:filesystems/libblkid \
		help2man:misc/help2man \
		${LOCALBASE}/libdata/pkgconfig/fwupd-efi.pc:sysutils/fwupd-efi \
		noto-sans>0:x11-fonts/noto-sans \
		${PYTHON_PKGNAMEPREFIX}Jinja2>0:devel/py-Jinja2@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pygobject>0:devel/py-pygobject@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pangocffi>0:x11-toolkits/py-pangocffi@${PY_FLAVOR} \
		valgrind>0:devel/valgrind
LIB_DEPENDS=	libcbor.so:devel/libcbor \
		libcurl.so:ftp/curl \
		libdrm.so:graphics/libdrm \
		libelf.so:devel/libelf \
		libgcab-1.0.so:archivers/gcab \
		libgnutls.so:security/gnutls \
		libgpg-error.so:security/libgpg-error \
		libgpgme.so:security/gpgme \
		libgusb.so:devel/libgusb \
		libjson-glib-1.0.so:devel/json-glib \
		libprotobuf-c.so:devel/protobuf-c \
		libxmlb.so:textproc/libxmlb
RUN_DEPENDS=	blkid:filesystems/libblkid \
		bsdisks:sysutils/bsdisks \
		dbus-daemon:devel/dbus \
		${LOCALBASE}/libdata/pkgconfig/fwupd-efi.pc:sysutils/fwupd-efi \
		valgrind>0:devel/valgrind

NOT_FOR_ARCHS=	i386 powerpc powerpc64 powerpc64le
NOT_FOR_ARCHS_REASON=	requires libefivar from base, which is not built on this architecture

USES=		cmake:indirect cpe gettext gnome inotify libarchive meson pkgconfig python readline shebangfix sqlite vala:build
USE_GITHUB=	yes
USE_GNOME=	glib20 introspection:build
USE_LDCONFIG=	yes
USE_RC_SUBR=	fwupd

OPTIONS_DEFINE=	DOCS TEST
OPTIONS_SUB=	yes

DOCS_BUILD_DEPENDS=	gtkdoc-scan:textproc/gtk-doc \
			${PYTHON_PKGNAMEPREFIX}gi-docgen>0:textproc/py-gi-docgen@${PY_FLAVOR}
DOCS_MESON_ENABLED=	docs
TEST_MESON_TRUE=	tests

SHEBANG_GLOB=	*.py

MESON_ARGS+=	-Dlibmnl=disabled \
		-Dlogind=disabled \
		-Dpolkit=disabled \
		-Dsystemd=disabled \
		-Dpassim=disabled \
		-Dhsi=disabled \
		-Dumockdev_tests=disabled \
		-Dplugin_modem_manager=disabled \
		-Dpython=${PYTHON_CMD}

.include <bsd.port.mk>
