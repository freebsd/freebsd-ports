PORTNAME=	rebar3_hex
PORTVERSION=	7.5.1
DISTVERSIONPREFIX=	v
CATEGORIES=	devel
PKGNAMEPREFIX=	erlang-

MAINTAINER=	erlang@FreeBSD.org
COMMENT=	Rebar3 Hex library
WWW=		https://github.com/erlef/rebar3_hex

LICENSE=	APACHE20

USES=			erlang:rebar3
USE_GITHUB=		yes
GH_ACCOUNT=		erlef
HEX_CORE_VERSION=	0.21.1
VERL_VERSION=		1.1.1
GH_TUPLE=		hexpm:hex_core:v${HEX_CORE_VERSION}:hex_core/_checkouts/hex_core \
			jelly-beam:verl:v${VERL_VERSION}:verl/_checkouts/verl

NO_ARCH=	yes

PLIST_SUB=	HEX_CORE_VERSION=${HEX_CORE_VERSION} \
		VERL_VERSION=${VERL_VERSION}

OPTIONS_DEFINE=	DOCS

post-patch:
	${REINPLACE_CMD} -i '' -e '/^{project_plugins, /d' ${WRKSRC}/rebar.config

post-install:
	@${MKDIR} ${STAGEDIR}${PREFIX}/lib/erlang/lib/hex_core-${HEX_CORE_VERSION}/ebin \
		${STAGEDIR}${PREFIX}/lib/erlang/lib/hex_core-${HEX_CORE_VERSION}/src \
		${STAGEDIR}${PREFIX}/lib/erlang/lib/verl-${VERL_VERSION}/ebin \
		${STAGEDIR}${PREFIX}/lib/erlang/lib/verl-${VERL_VERSION}/src
	cd ${WRKSRC}/_build/${REBAR_PROFILE}/checkouts/hex_core/ebin && \
		${COPYTREE_SHARE} \* ${STAGEDIR}${PREFIX}/lib/erlang/lib/hex_core-${HEX_CORE_VERSION}/ebin
	cd ${WRKSRC}/_build/${REBAR_PROFILE}/checkouts/hex_core/src && \
		${COPYTREE_SHARE} \* ${STAGEDIR}${PREFIX}/lib/erlang/lib/hex_core-${HEX_CORE_VERSION}/src
	cd ${WRKSRC}/_build/${REBAR_PROFILE}/checkouts/verl/ebin && \
		${COPYTREE_SHARE} \* ${STAGEDIR}${PREFIX}/lib/erlang/lib/verl-${VERL_VERSION}/ebin
	cd ${WRKSRC}/_build/${REBAR_PROFILE}/checkouts/verl/src && \
		${COPYTREE_SHARE} \* ${STAGEDIR}${PREFIX}/lib/erlang/lib/verl-${VERL_VERSION}/src

post-stage:
	@cd ${STAGEDIR}${PREFIX} && \
		${FIND} lib/erlang/lib -type f | ${SORT} >> ${TMPPLIST}

.include <bsd.port.mk>
