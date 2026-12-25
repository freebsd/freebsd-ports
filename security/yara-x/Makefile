PORTNAME=	yara-x
DISTVERSIONPREFIX=	v
DISTVERSION=	1.25.0
CATEGORIES=	security

MAINTAINER=	thierry@FreeBSD.org
COMMENT=	Rewrite of YARA in Rust
WWW=		https://virustotal.github.io/yara-x/

LICENSE=	BSD-3-Clause
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		cargo
CARGO_INSTALL_PATH=	cli

USE_GITHUB=	yes
GH_ACCOUNT=	VirusTotal

PLIST_FILES=	bin/yr

.include <bsd.port.mk>
