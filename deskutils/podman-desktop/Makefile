PORTNAME=	podman-desktop
PORTVERSION=	1.28.3
PORTREVISION=	17
DISTVERSIONSUFFIX=-x64
CATEGORIES=	deskutils
MASTER_SITES=	https://github.com/arrowd/podman-desktop/releases/download/v${PORTVERSION}/ \
		https://raw.githubusercontent.com/podman-desktop/podman-desktop/refs/tags/v${PORTVERSION}/buildResources/:icon
DISTFILES=	${DISTNAME}${EXTRACT_SUFX} \
		icon.svg:icon
EXTRACT_ONLY=	${DISTNAME}${EXTRACT_SUFX}

MAINTAINER=	arrowd@FreeBSD.org
COMMENT=	Graphical tool for developing on containers and Kubernetes
WWW=		https://podman-desktop.io/

LICENSE=	Apache-2.0

ONLY_FOR_ARCHS=	amd64

RUN_DEPENDS=	bash:shells/bash \
		kubectl:sysutils/kubectl \
		minikube:sysutils/minikube \
		podman-compose:sysutils/podman-compose

USES=		cpe desktop-file-utils electronfix:42 shared-mime-info

CPE_VENDOR=	linuxfoundation
CPE_PRODUCT=	${PORTNAME:tl:S/-/_/g}

ELECTRONFIX_MAIN_EXECUTABLE=	podman-desktop
SUB_FILES=	podman-desktop
NO_BUILD=	yes
DIST_SUBDIR=	${PORTNAME}

do-install:
	cd ${WRKSRC} && ${COPYTREE_SHARE} \* ${STAGEDIR}${DATADIR}
	${INSTALL_SCRIPT} ${WRKDIR}/podman-desktop ${STAGEDIR}${PREFIX}/bin
	${INSTALL_DATA} ${PATCHDIR}/podman-desktop.desktop ${STAGEDIR}${DESKTOPDIR}/podman-desktop.desktop
	${MKDIR} ${STAGEDIR}${PREFIX}/share/icons/hicolor/scalable/apps/
	${INSTALL_DATA} \
		${DISTDIR}/${DIST_SUBDIR}/icon.svg \
		${STAGEDIR}${PREFIX}/share/icons/hicolor/scalable/apps/podman-desktop.svg

.include <bsd.port.mk>
