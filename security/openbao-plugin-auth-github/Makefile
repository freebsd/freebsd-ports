PORTNAME=	openbao-plugin-auth-github
DISTVERSIONPREFIX=	auth-github-v
DISTVERSION=	0.0.2
CATEGORIES=	security

MAINTAINER=	dch@FreeBSD.org
COMMENT=	GitHub auth method plugin for OpenBao
WWW=		https://github.com/openbao/openbao-plugins

LICENSE=	MPL20
LICENSE_FILE=	${WRKSRC}/LICENSE

RUN_DEPENDS=	bao:security/openbao

USES=		go:1.27+,modules
USE_GITHUB=	yes
GH_ACCOUNT=	openbao
GH_PROJECT=	openbao-plugins

GO_MOD_DIST=	github
GO_MODULE=	github.com/openbao/openbao-plugins
GO_TARGET=	./auth/github/cmd:${PREFIX}/${PLUGIN_DIR}/${PORTNAME}
GO_BUILDFLAGS=	-ldflags="-s -w \
		-X ${GO_MODULE}/auth/github.pluginVersion=v${DISTVERSION}"
CGO_ENABLED=	0

SUB_FILES=	pkg-message
SUB_LIST=	PLUGIN_DIR=${PLUGIN_DIR} \
		VERSION=${DISTVERSION}

PLIST_FILES=	${PLUGIN_DIR}/${PORTNAME}

PLUGIN_DIR=	libexec/openbao/plugins

.include <bsd.port.mk>
