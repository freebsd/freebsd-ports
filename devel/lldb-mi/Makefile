PORTNAME=	lldb-mi
DISTVERSION=	g20261026
CATEGORIES=	devel lang

MAINTAINER=	arrowd@FreeBSD.org
COMMENT=	Machine interface driver for the LLDB debugger
WWW=		https://lldb.llvm.org/

LICENSE=	APACHE20
LICENSE_FILE=	${WRKSRC}/LICENSE.TXT

USES=		cmake llvm:lib,noexport

USE_GITHUB=	yes
GH_ACCOUNT=	lldb-tools
GH_TAGNAME=	66d422a572e06a3a904ce9a128f23125c62805e3

PLIST_FILES=	bin/lldb-mi

.include <bsd.port.mk>
