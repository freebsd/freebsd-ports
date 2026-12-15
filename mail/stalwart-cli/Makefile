PORTNAME=	stalwart-cli
DISTVERSIONPREFIX=	v
DISTVERSION=	2.0.1
PORTREVISION=	1
CATEGORIES=	mail

MAINTAINER=	jsi@jules.de
COMMENT=	Command line and TUI administration tool for Stalwart
WWW=		https://stalw.art/docs/management/cli/

LICENSE=			AGPL-3.0-only LicenseRef-SEL
LICENSE_COMB=			dual
LICENSE_NAME_LicenseRef-SEL=	Stalwart Enterprise License 2.0
LICENSE_FILE_AGPL-3.0-only=	${WRKSRC}/LICENSES/AGPL-3.0-only.txt
LICENSE_FILE_LicenseRef-SEL=	${WRKSRC}/LICENSES/LicenseRef-SEL.txt
LICENSE_PERMS_LicenseRef-SEL=	pkg-mirror auto-accept

USES=		cargo
USE_GITHUB=	yes
GH_ACCOUNT=	stalwartlabs
GH_PROJECT=	cli

PLIST_FILES=	bin/stalwart-cli

.include <bsd.port.mk>
