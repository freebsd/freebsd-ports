PORTNAME=	netcat
PORTVERSION=	1.10
PORTREVISION=	5
CATEGORIES=	net
		
USE_GITHUB=	yes
GH_ACCOUNT=	cschuber
GH_PROJECT=	netcat
GH_TAGNAME=	6074016

MAINTAINER=	cy@FreeBSD.org
COMMENT=	Simple utility which reads and writes data across network connections
WWW=		http://nc110.sourceforge.net/

USES=		tar:tgz

CFLAGS+=	-D${OPSYS:tu} -Wno-int-conversion
LDFLAGS+=	-static

PORTDOCS=	README
PLIST_FILES=	bin/netcat share/man/man1/netcat.1.gz

OPTIONS_DEFINE=	IPV6 TELNET GAPING DOCS
OPTIONS_DEFAULT=TELNET GAPING
TELNET_DESC=	Enable TELNET support
GAPING_DESC=	Enable GAPING_SECURITY_HOLE support

IPV6_CFLAGS=	-DINET6
TELNET_CFLAGS=	-DTELNET
GAPING_CFLAGS=	-DGAPING_SECURITY_HOLE

post-patch:
	@${SED} -e 's|%%DOCSDIR%%|${DOCSDIR}|g' ${FILESDIR}/nc.1 \
		> ${WRKDIR}/${PORTNAME}.1

do-build:
	cd ${WRKSRC} && ${CC} ${CFLAGS} ${PORTNAME}.c -o ${PORTNAME} ${LDFLAGS}

do-install:
	${INSTALL_PROGRAM} ${WRKSRC}/${PORTNAME} ${STAGEDIR}${PREFIX}/bin
	${INSTALL_MAN} ${WRKDIR}/${PORTNAME}.1 ${STAGEDIR}${PREFIX}/share/man/man1

do-install-DOCS-on:
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
	${INSTALL_DATA} ${WRKSRC}/README ${STAGEDIR}${DOCSDIR}

.include <bsd.port.mk>
