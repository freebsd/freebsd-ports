PORTNAME=	goimapnotify
DISTVERSION=	2.6.0
CATEGORIES=	mail

MAINTAINER=	juw@posteo.de
COMMENT=	Execute scripts on IMAP mailbox changes using IDLE
WWW=		https://gitlab.com/shackra/goimapnotify

LICENSE=	GPLv3
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		go:modules
USE_GITLAB=	yes
GL_ACCOUNT=	shackra
USE_RC_SUBR=	${PORTNAME}

GO_TARGET=	./cmd/${PORTNAME}
_BUILD_COMMIT=	7bcb676d
GO_LDFLAGS=	-X main.commit=${_BUILD_COMMIT} \
		-X main.gittag=${DISTVERSIONFULL} \
		-X main.branch=master

SUB_FILES=	pkg-message
SUB_LIST=	ETCDIR="${ETCDIR}" \
		GROUPS="${IMAPNOTIFYGROUP}" \
		USERS="${IMAPNOTIFYUSER}"

IMAPNOTIFYUSER?=	${PORTNAME}
IMAPNOTIFYGROUP?=	${PORTNAME}
.if ${IMAPNOTIFYUSER} == ${PORTNAME}
USERS=		${PORTNAME}
.endif
.if ${IMAPNOTIFYGROUP} == ${PORTNAME}
GROUPS=		${PORTNAME}
.endif

PLIST_FILES=	"@sample(${USERS},${GROUPS},640) ${ETCDIR}/${PORTNAME}.yaml.sample" \
		bin/${PORTNAME}

post-install:
	@${MKDIR} ${STAGEDIR}${ETCDIR}
	${INSTALL_DATA} ${FILESDIR}/${PORTNAME}.yaml.sample \
		${STAGEDIR}${ETCDIR}

.include <bsd.port.mk>
