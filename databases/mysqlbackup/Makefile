PORTNAME=	mysqlbackup
PORTVERSION=	2.8
PORTREVISION=	1
CATEGORIES=	databases
MASTER_SITES=	ftp://ftp.renatasystems.org/pub/FreeBSD/ports/distfiles/

MAINTAINER=	ports@FreeBSD.org
COMMENT=	Creates MySQL backups on a periodic basis
WWW=		https://code.google.com/archive/p/mysqlbackup/

LICENSE=	BSD2CLAUSE
LICENSE_FILE=	${WRKSRC}/LICENSE

DEPRECATED=	Abandoned upstream, replica mode silently fails with MySQL 8.4, use databases/mydumper instead
EXPIRATION_DATE=2027-01-31

USES=		mysql
NO_BUILD=	yes
NO_ARCH=	yes

PERIODICS=	200.mysqlbackup.daily \
		200.mysqlbackup.weekly \
		200.mysqlbackup.monthly

PLIST_FILES=	bin/mysqlbackup \
		${PERIODICS:C,^(.*)\.(.*)$,\2/\1,:S,^,etc/periodic/,} \
		share/man/man1/mysqlbackup.1.gz

pre-install:
	@${REINPLACE_CMD} ${SUB_LIST:S,$,!g,:S,^, -e s!%%,:S,=,%%!,} \
		${PERIODICS:S,^,${WRKSRC}/,}

do-install:
.for periodic in ${PERIODICS}
	@${MKDIR} ${STAGEDIR}${PREFIX}/etc/periodic/${periodic:E}
	${INSTALL_SCRIPT} ${WRKSRC}/${periodic} \
		${STAGEDIR}${PREFIX}/etc/periodic/${periodic:E}/${periodic:R}
.endfor
	${INSTALL_MAN} ${WRKSRC}/mysqlbackup.1 \
		${STAGEDIR}${PREFIX}/share//man/man1/mysqlbackup.1
	${INSTALL_SCRIPT} ${WRKSRC}/mysqlbackup \
		${STAGEDIR}${PREFIX}/bin/mysqlbackup

.include <bsd.port.mk>
