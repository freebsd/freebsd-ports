PORTNAME=	yarilo
DISTVERSIONPREFIX=	v
DISTVERSION=	2.4.9
CATEGORIES=	mail

MAINTAINER=	bsdport@yarilomail.org
COMMENT=	Multi-process IMAP, POP3, LMTP, Submission and JMAP mail server
WWW=		https://doc.yarilomail.org/

LICENSE=	AGPLv3
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		go:1.27+,modules
GO_MODULE=	github.com/yarilomail/yarilo/v2
GO_ENV+=	GOTOOLCHAIN=local
GO_LDFLAGS=	-X ${GO_MODULE}/pkg/build.Version=${DISTVERSION} -X \
		${GO_MODULE}/pkg/build.ChartVersion=${DISTVERSION}

YARILO_LIBEXEC=	yarilo yarilo-auth yarilo-backend-api yarilo-backend-reg \
		yarilo-dict yarilo-director yarilo-imap yarilo-imap-login \
		yarilo-jmap yarilo-jmap-login yarilo-lmtp yarilo-lmtp-login \
		yarilo-locks yarilo-managesieve yarilo-managesieve-login \
		yarilo-pop3 yarilo-pop3-login yarilo-quota-status \
		yarilo-sasl-login yarilo-submission yarilo-submission-login \
		yarilo-warden
YARILO_SBIN=	yarctl yarilo-master yarilo-migrate
.for b in ${YARILO_LIBEXEC}
GO_TARGET+=	./app/${b}:${PREFIX}/libexec/yarilo/${b}
.endfor
.for b in ${YARILO_SBIN}
GO_TARGET+=	./app/${b}:${PREFIX}/sbin/${b}
.endfor

USE_RC_SUBR=	yarilo
SUB_FILES=	pkg-message yarilo-logreopen yarilo.newsyslog.conf \
		yarilo.yaml.sample

USERS=		yarilo
GROUPS=		yarilo

OPTIONS_DEFINE=		FTS REDIS
OPTIONS_DEFAULT=	FTS
OPTIONS_SUB=		yes

FTS_DESC=	Full-text search: flatcurve engine on Xapian (yarilo-fts)
REDIS_DESC=	Redis for state shared across hosts (warden, tokens, locks)

FTS_LIB_DEPENDS=	libxapian.so:databases/xapian-core
REDIS_RUN_DEPENDS=	redis-server:databases/redis

post-build-FTS-on:
	(cd ${GO_WRKSRC} && ${SETENVI} ${WRK_ENV} ${MAKE_ENV} ${GO_ENV} \
		CGO_CXXFLAGS="-I${LOCALBASE}/include" GOMAXPROCS=${MAKE_JOBS_NUMBER} GOPROXY=off ${GO_CMD} build \
		${GO_BUILDFLAGS} -tags flatcurve \
		-o ${GO_WRKDIR_BIN}/yarilo-fts ./app/yarilo-fts)

post-install:
	${MKDIR} ${STAGEDIR}${ETCDIR}/tls \
		${STAGEDIR}/var/db/yarilo/auth ${STAGEDIR}/var/db/yarilo/state \
		${STAGEDIR}/var/mail/vhosts ${STAGEDIR}/var/log/yarilo
	${INSTALL_DATA} ${WRKDIR}/yarilo.yaml.sample ${STAGEDIR}${ETCDIR}
	${INSTALL_SCRIPT} ${WRKDIR}/yarilo-logreopen \
		${STAGEDIR}${PREFIX}/libexec/yarilo
	${MKDIR} ${STAGEDIR}${PREFIX}/etc/newsyslog.conf.d
	${INSTALL_DATA} ${WRKDIR}/yarilo.newsyslog.conf \
		${STAGEDIR}${PREFIX}/etc/newsyslog.conf.d/yarilo.conf

post-install-FTS-on:
	${INSTALL_PROGRAM} ${GO_WRKDIR_BIN}/yarilo-fts \
		${STAGEDIR}${PREFIX}/libexec/yarilo/yarilo-fts

.include <bsd.port.mk>
