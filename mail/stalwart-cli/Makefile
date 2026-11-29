PORTNAME=	stalwart-cli
DISTVERSIONPREFIX=	v
DISTVERSION=	2.0.1
CATEGORIES=	mail

MAINTAINER=	jsi@jules.de
COMMENT=	Command line and TUI administration tool for Stalwart
WWW=		https://stalw.art/docs/management/cli/

LICENSE=		AGPLv3 SELv2
LICENSE_COMB=		multi
LICENSE_NAME_SELv2=	Stalwart Enterprise License 2.0
LICENSE_FILE_AGPLv3=	${WRKSRC}/LICENSES/AGPL-3.0-only.txt
LICENSE_FILE_SELv2=	${WRKSRC}/LICENSES/LicenseRef-SEL.txt
LICENSE_PERMS_SELv2=	pkg-mirror auto-accept

USES=		cargo
USE_GITHUB=	yes
GH_ACCOUNT=	stalwartlabs
GH_PROJECT=	cli

PLIST_FILES=	bin/stalwart-cli

.include <bsd.port.mk>
