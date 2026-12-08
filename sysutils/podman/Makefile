PORTNAME=	podman
DISTVERSIONPREFIX=	v
DISTVERSION=	5.8.10
PORTREVISION=	1
CATEGORIES=	sysutils

MAINTAINER=	dfr@FreeBSD.org
COMMENT=	Manage Pods, Containers and Container Images
WWW=		https://podman.io/

LICENSE=	APACHE20
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	bash:shells/bash \
		ggrep:textproc/gnugrep \
		go-md2man:textproc/go-md2man \
		gsed:textproc/gsed
LIB_DEPENDS=	libgpgme.so:security/gpgme
RUN_DEPENDS=	conmon:sysutils/conmon \
		containernetworking-plugins>=0:net/containernetworking-plugins \
		container-libs-common>=0:sysutils/containers-common \
		ocijail:sysutils/ocijail

USES=		cpe gmake go:no_targets pkgconfig python:build shebangfix
USE_GITHUB=	yes
GH_ACCOUNT=	podman-container-tools
USE_RC_SUBR=	podman podman_service

CPE_VENDOR=	podman_project

SHEBANG_FILES=	${WRKSRC}/hack/markdown-preprocess
MAKE_ARGS=	SHELL=${LOCALBASE}/bin/bash
MAKE_ENV+=	GOTOOLCHAIN=local

INSTALL_TARGET=	install install.completions

.include <bsd.port.mk>
