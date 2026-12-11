PORTNAME=	ekphos
DISTVERSIONPREFIX=	v
DISTVERSION=	0.60.50
PORTREVISION=	0
CATEGORIES=	deskutils

MAINTAINER=	nivit@FreeBSD.org
COMMENT=	Lightweight, fast, terminal-based markdown research tool
WWW=		https://ekphos.nostacks.xyz/

LICENSE=	0BSD Apache-2.0 BSD-2-Clause BSD-3-Clause BSL-1.0 CC0-1.0 \
		CDLA20 ISC MIT MPL-2.0 Unicode-3.0 Unlicense Zlib
LICENSE_COMB=	multi
LICENSE_NAME_CDLA20=	Community Data License Agreement – Permissive, Version 2.0
LICENSE_TEXT_CDLA20=	See https://cdla.dev/permissive-2-0/
LICENSE_PERMS_CDLA20=	dist-mirror dist-sell pkg-mirror pkg-sell auto-accept

RUN_DEPENDS=	xdg-open:devel/xdg-utils

USES=		cargo gmake
USE_GITHUB=	yes
GH_ACCOUNT=	nostacks

PLIST_FILES=	bin/ekphos

.include <bsd.port.mk>
