PORTNAME=	egress-monitor
DISTVERSION=	0.0.6
CATEGORIES=	sysutils

MAINTAINER=	meka@sys.it.com
COMMENT=	Set network interface groups based on default routes
WWW=		https://github.com/mekanix/egress-monitor

LICENSE=	BSD2CLAUSE
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		uidfix

USE_GITHUB=	yes
GH_ACCOUNT=	mekanix
USE_RC_SUBR=	egress-monitor

MAKE_ARGS=	MANDIR="${PREFIX}/share/man/man"

SUB_FILES=	pkg-message

PLIST_FILES=	sbin/egress-monitor \
		share/man/man1/egress-monitor.1.gz

.include <bsd.port.mk>
