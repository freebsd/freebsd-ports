PORTNAME=	smartmontools
DISTVERSION=	8.0
CATEGORIES=	sysutils

MASTER_SITES=	https://github.com/${PORTNAME}/${PORTNAME}/releases/download/v${PORTVERSION}/

MAINTAINER=	samm@FreeBSD.org
COMMENT=	S.M.A.R.T. disk monitoring tools
WWW=		https://www.smartmontools.org

LICENSE=	GPLv2+
LICENSE_FILE=	${WRKSRC}/COPYING

USES=		compiler:c++11-lib cpe shebangfix

SHEBANG_FILES=	doc/examplescripts/*

USE_RC_SUBR=	smartd

GNU_CONFIGURE=	yes
CONFIGURE_ARGS=	--disable-dependency-tracking \
		--enable-sample \
		--with-devel=no \
		--with-gnupg=yes \
		--with-nvme-devicescan=yes

SUB_FILES=	pkg-message smart
PORTDOCS=	*

OPTIONS_DEFINE=	DOCS

post-install:
	@${MKDIR} ${STAGEDIR}${PREFIX}/etc/periodic/daily
	${INSTALL_SCRIPT} ${WRKDIR}/smart \
		${STAGEDIR}${PREFIX}/etc/periodic/daily
	${MV} ${STAGEDIR}${DATADIR}/drivedb.h \
		${STAGEDIR}${DATADIR}/drivedb.h.sample

.include <bsd.port.mk>
