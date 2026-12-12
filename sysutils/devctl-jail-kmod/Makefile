PORTNAME=	devctl-jail-kmod
DISTVERSION=	g20230518
PORTREVISION=	1
CATEGORIES=	sysutils

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	Module to expose jail lifecycle events

LICENSE=	BSD-2-Clause BSD-3-Clause
LICENSE_COMB= multi
LICENSE_FILE_BSD-2-Clause=    ${WRKSRC}/devctl.h
LICENSE_FILE_BSD-3-Clause=    ${WRKSRC}/LICENSE

USES=	kmod uidfix
USE_GITHUB=	yes
GH_ACCOUNT=	fubarnetes
GH_PROJECT=	kmod_devctl_jail
GH_TAGNAME=	c5a9a4abe24

PLIST_FILES=	${KMODDIR}/devctl_jail.ko \
		"@dir /%%KMODDIR%%"

.include <bsd.port.mk>
