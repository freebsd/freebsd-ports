PORTNAME=	nqptp
DISTVERSION=	1.2.9
CATEGORIES=	net

MAINTAINER=	ehaupt@FreeBSD.org
COMMENT=	Not Quite PTP
WWW=		https://github.com/mikebrady/nqptp

LICENSE=	GPL-2.0-only
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		autoreconf cpe
USE_GITHUB=	yes
GH_ACCOUNT=	mikebrady

CPE_VENDOR=	mikebrady
CPE_PRODUCT=	not_quite_ptp

GNU_CONFIGURE=	yes

PLIST_FILES=	bin/nqptp \
		etc/rc.d/nqptp \
		share/man/man8/nqptp.8.gz

post-install:
	${INSTALL_SCRIPT} ${WRKSRC}/nqptp.freebsd \
		${STAGEDIR}$/${PREFIX}/etc/rc.d/${PORTNAME}

.include <bsd.port.mk>
