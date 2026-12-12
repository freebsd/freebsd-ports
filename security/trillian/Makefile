PORTNAME=	trillian
DISTVERSIONPREFIX=	v
DISTVERSION=	1.8.1
CATEGORIES=	security

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	General transparency
WWW=		https://github.com/google/trillian

LICENSE=	Apache-2.0 MPL-2.0
LICENSE_COMB=	multi
LICENSE_FILE_Apache-2.0=	${WRKSRC}/LICENSE
LICENSE_FILE_MPL-2.0=	${WRKDIR}/go/pkg/mod/github.com/go-sql-driver/mysql@v1.10.1/LICENSE

USES=		go:modules
USE_RC_SUBR=	trillian_log_server trillian_log_signer

GO_MODULE=	github.com/google/trillian
GO_TARGET=	./cmd/createtree \
		./cmd/deletetree \
		./cmd/trillian_log_server \
		./cmd/trillian_log_signer \
		./cmd/updatetree

USERS=		${PORTNAME}
GROUPS=		${PORTNAME}

post-install:
	${MKDIR} ${STAGEDIR}${ETCDIR}
	${INSTALL_DATA} ${FILESDIR}/trillian_log_server.conf \
		${STAGEDIR}${ETCDIR}/trillian_log_server.conf.sample
	${INSTALL_DATA} ${FILESDIR}/trillian_log_signer.conf \
		${STAGEDIR}${ETCDIR}/trillian_log_signer.conf.sample

.include <bsd.port.mk>
