PORTNAME=	greyfix
PORTVERSION=	0.4.0
PORTREVISION=	3
CATEGORIES=	mail
MASTER_SITES=	http://www.kim-minh.com/pub/greyfix/ \
		http://stereochro.me/distfiles/

MAINTAINER=	k@stereochro.me
COMMENT=	Greylisting policy daemon for Postfix
WWW=		https://www.kim-minh.com/pub/greyfix/

DEPRECATED=	Distfile has no license, upstream license is not compatible with databases/db18
EXPIRATION_DATE=2027-01-31

SUB_FILES=	pkg-message

USES=		bdb:5+
GNU_CONFIGURE=	yes
CONFIGURE_ARGS+=--with-berkeleydb-libdir=${BDB_LIB_DIR} \
		--with-berkeleydb-includedir=${BDB_INCLUDE_DIR} \
		--localstatedir=/var

post-patch:
	@${REINPLACE_CMD} 's|-ldb|-l${BDB_LIB_NAME}|g' ${WRKSRC}/configure
	@${REINPLACE_CMD} 's|$$(localstatedir)/lib|$$(localstatedir)/db|' \
		${WRKSRC}/Makefile.in

do-install:
	@${MKDIR} ${STAGEDIR}/var/db/greyfix
	${INSTALL_PROGRAM} ${WRKSRC}/greyfix ${STAGEDIR}${PREFIX}/sbin
	${INSTALL_MAN} ${FILESDIR}/greyfix.8 ${STAGEDIR}${PREFIX}/share/man/man8/

.include <bsd.port.mk>
