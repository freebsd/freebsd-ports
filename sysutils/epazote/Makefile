PORTNAME=	epazote
PORTVERSION=	5.2.0
PORTREVISION=	1
CATEGORIES=	sysutils

MAINTAINER=	nbari@tequila.io
COMMENT=	Automated HTTP (microservices) supervisor
WWW=		https://epazote.io \
		https://github.com/epazote/epazote

LICENSE=	BSD3CLAUSE
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		cargo

# Mk/Features/lto.mk forces panic=abort. epazote refuses that: a panicking
# service task must unwind, and Drop must still reap timed-out commands.
WITHOUT_LTO=	yes

USE_GITHUB=	yes

PLIST_FILES=	bin/epazote

.include <bsd.port.mk>
