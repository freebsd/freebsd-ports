PORTNAME=	bino
DISTVERSION=	2.8
CATEGORIES=	multimedia

MAINTAINER=	i@levsha.me
COMMENT=	3D video player with multi-display support
WWW=		https://bino3d.org

LICENSE=	GPLv3+
LICENSE_FILE=	${WRKSRC}/LICENSE.md

USES=		cmake compiler:c++17-lang desktop-file-utils qt:6 tar:xz

USE_GITHUB=	yes
GH_ACCOUNT=	marlam
GH_TAGNAME=	${PORTNAME}-${DISTVERSION}

USE_QT=		base multimedia svg tools:build

OPTIONS_DEFINE=	DOCS
OPTIONS_SUB=	yes

DOCS_BUILD_DEPENDS=	pandoc:textproc/hs-pandoc

.include <bsd.port.mk>
