PORTNAME=	qmailadmin_login
PORTVERSION=	1.1
PORTREVISION=	5
CATEGORIES=	mail www
DISTNAME=	${PORTNAME}-${PORTVERSION}-1.4.3

MAINTAINER=	ports@FreeBSD.org
COMMENT=	Using the QmailAdmin cgi interface from SquirrelMail
WWW=		https://www.squirrelmail.org

DEPRECATED=	Abandoned upstream since 2005
EXPIRATION_DATE=	2027-01-31

RUN_DEPENDS=	${LOCALBASE}/www/cgi-bin.default/qmailadmin/qmailadmin:mail/qmailadmin

USE_GENERIC_PKGMESSAGE=	yes

.include "${.CURDIR}/../squirrelmail/bsd.squirrelmail.mk"
.include <bsd.port.mk>
