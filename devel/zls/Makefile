PORTNAME=	zls
DISTVERSION=	0.17.0
CATEGORIES=	devel

MAINTAINER=	kenrap@FreeBSD.org
COMMENT=	Zig LSP implementation + Zig Language Server
WWW=		https://github.com/zigtools/zls

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

RUN_DEPENDS=	${ZIG_CMD}:${ZIG_PORT}

USES=		zig

USE_GITHUB=	yes
GH_ACCOUNT=	zigtools

PLIST_FILES=	bin/${PORTNAME}

post-patch:
# Respect PREFIX for global_configuration
	${REINPLACE_CMD} -e 's,/etc,${PREFIX}&,' ${WRKSRC_known_folders}/known-folders.zig

.include <bsd.port.mk>
