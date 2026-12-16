PORTNAME=	postgrest
DISTVERSIONPREFIX=	v
DISTVERSION=	16.6
PORTREVISION=	1
CATEGORIES=	www databases haskell

MAINTAINER=	haskell@FreeBSD.org
COMMENT=	PostgREST create a REST API to an existing Postgres database
WWW=		https://postgrest.org/ \
		https://github.com/PostgREST/postgrest/

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

ONLY_FOR_ARCHS=	amd64 i386 powerpc64 powerpc64le

BUILD_DEPENDS=	pg_config:databases/postgresql${PGSQL_DEFAULT}-client

USES=		cabal pgsql
USE_GITHUB=	yes
GH_ACCOUNT=	PostgREST
USE_RC_SUBR=	postgrest

CABAL_PROJECT=	remove
SKIP_CABAL_PLIST=	yes

# Restrict to stable (even) versions, indicated by the second component.
PORTSCOUT=	limitw:1,even
SUB_FILES=	default.conf
SUB_LIST=	ETCDIR=${ETCDIR} \
		POSTGREST_GROUP=${POSTGREST_GROUP} \
		POSTGREST_USER=${POSTGREST_USER}

USERS=		${POSTGREST_USER}
GROUPS=		${POSTGREST_GROUP}

PLIST_FILES=	"@sample ${ETCDIR}/default.conf.sample" \
		sbin/postgrest
PLIST_SUB=	ETCDIR=${ETCDIR} \
		POSTGREST_GROUP=${POSTGREST_GROUP} \
		POSTGREST_USER=${POSTGREST_USER}

BUILD_ARGS=		--allow-newer=fuzzyset:text # workaround
POSTGREST_GROUP?=	postgrest
POSTGREST_USER?=	postgrest

do-install:
	${MKDIR} ${STAGEDIR}${ETCDIR}
	${INSTALL_DATA} ${WRKDIR}/default.conf \
		${STAGEDIR}${ETCDIR}/default.conf.sample
	${INSTALL_PROGRAM} \
		$$(${FIND} ${WRKSRC}/dist-newstyle -name ${PORTNAME} -type f -perm +111) \
		${STAGEDIR}${PREFIX}/sbin/${PORTNAME}

.include <bsd.port.mk>
