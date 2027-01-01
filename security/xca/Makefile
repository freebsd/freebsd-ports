PORTNAME=	xca
PORTVERSION=	2.9.0
PORTREVISION=	1
CATEGORIES=	security
MASTER_SITES=	https://github.com/chris2511/xca/releases/download/RELEASE.${PORTVERSION}/
PKGNAMESUFFIX=	-qt6

MAINTAINER=	madpilot@FreeBSD.org
COMMENT=	Graphical certification authority
WWW=		https://hohnstaedt.de/xca

LICENSE=	BSD-3-Clause
LICENSE_FILE=	${WRKSRC}/COPYRIGHT

CONFLICTS_INSTALL=	${PORTNAME}

USES=		cmake compiler:c++17-lang desktop-file-utils gl localbase \
		pkgconfig qt:6 shared-mime-info ssl
USE_GL=		opengl
USE_QT=		base sqldriver-sqlite tools
CMAKE_ARGS=	-DQTFIXEDVERSION:STRING=Qt6

OPTIONS_DEFINE=	DOCS

DOCS_BUILD_DEPENDS=	sphinx-build:textproc/py-sphinx

.include <bsd.port.mk>
