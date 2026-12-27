PORTNAME=	impeccable
DISTVERSIONPREFIX=	engine-v
DISTVERSION=	0.1.34
CATEGORIES=	devel

MAINTAINER=	dch@FreeBSD.org
COMMENT=	Design anti-pattern and quality detector for agent-generated UI
WWW=		https://impeccable.style

LICENSE=	Apache-2.0
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		cargo
USE_GITHUB=	yes
GH_ACCOUNT=	pbakaus
GH_PROJECT=	impeccable

CARGO_INSTALL_PATH=	crates/cli

SUB_FILES=	pkg-message

PLIST_FILES=	bin/impeccable

.include <bsd.port.mk>
