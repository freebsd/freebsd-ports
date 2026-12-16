PORTNAME=	yarn
DISTVERSIONPREFIX=	v
DISTVERSION=	1.22.22
CATEGORIES=	www
MASTER_SITES=	https://yarnpkg.com/downloads/${DISTVERSION}/
PKGNAMESUFFIX=	${NODEJS_SUFFIX}

MAINTAINER=	tagattie@FreeBSD.org
COMMENT=	Package manager for node, alternative to npm
WWW=		https://classic.yarnpkg.com/ \
		https://github.com/yarnpkg/yarn

LICENSE=	BSD2CLAUSE
LICENSE_FILE=	${WRKSRC}/LICENSE

USES?=		nodejs:24,run
USES+=		cpe
CPE_VENDOR=	${PORTNAME}pkg

CONFLICTS_INSTALL=	yarn-node[0-9][0-9]

NO_ARCH=	yes
NO_BUILD=	yes

post-extract:
	@${RM} ${WRKSRC}/bin/*.cmd

do-install:
	@${MKDIR} ${STAGEDIR}${PREFIX}/lib/node_modules/yarn
	cd ${WRKSRC} && \
	${COPYTREE_SHARE} . ${STAGEDIR}${PREFIX}/lib/node_modules/yarn "! -name *.orig"
	${RLN} ${STAGEDIR}${PREFIX}/lib/node_modules/yarn/bin/yarn.js \
		${STAGEDIR}${PREFIX}/bin/yarn.js
	${RLN} ${STAGEDIR}${PREFIX}/lib/node_modules/yarn/bin/yarn \
		${STAGEDIR}${PREFIX}/bin/yarn
	${RLN} ${STAGEDIR}${PREFIX}/lib/node_modules/yarn/bin/yarnpkg \
		${STAGEDIR}${PREFIX}/bin/yarnpkg

.include <bsd.port.mk>
