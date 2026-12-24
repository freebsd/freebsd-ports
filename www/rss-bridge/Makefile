PORTNAME=	rss-bridge
DISTVERSION=	2026-12-19
PORTEPOCH=	1
CATEGORIES=	www
PKGNAMESUFFIX=	${PHP_PKGNAMESUFFIX}

MAINTAINER=	osidorkin@gmail.com
COMMENT=	RSS feed generator for websites missing it
WWW=		https://github.com/RSS-Bridge/rss-bridge

LICENSE=	UNLICENSE
LICENSE_FILE=	${WRKSRC}/UNLICENSE

USES=		php:web,flavors
USE_GITHUB=	yes
GH_ACCOUNT=	RSS-Bridge
USE_PHP=	curl dom filter mbstring simplexml zip
IGNORE_WITH_PHP=	82 83

NO_ARCH=	yes
NO_BUILD=	yes

PLIST_SUB=	WWWGRP=${WWWGRP} \
		WWWOWN=${WWWOWN}

OPTIONS_DEFINE=		SQLITE
OPTIONS_DEFAULT=	SQLITE
OPTIONS_SUB=		yes

SQLITE_DESC=	Enable sqlite-based cache support (requires sqlite)

SQLITE_USE=	PHP=sqlite3

do-install:
	@${MKDIR} ${STAGEDIR}${WWWDIR}
	@(cd ${WRKSRC} && ${COPYTREE_SHARE} "." ${STAGEDIR}${WWWDIR} "-not ( \
	    -name .git-blame-ignore-revs -or -name CONTRIBUTORS.md \
	    -or -name README.md -or -name LICENSE -or -name LICENSE.txt \
	    -or -name UNLICENSE -or -name app.json -or -name composer.json \
	    -or -name composer.lock -or -name docker-bake.hcl \
	    -or -name docker-entrypoint.sh \
	    -or -name phpstan.neon -or -name rector.php \
	    -or -path ./bin -or -path ./bin/cache-clear \
	    -or -path ./bin/cache-prune -or -path ./bin/test \
	    -or -path ./config -or -path ./config/nginx.conf \
	    -or -path ./config/php-fpm.conf -or -path ./config/php.ini \
	    -or -regex ./.devcontainer.* -or -regex ./contrib.* \
	    -or -regex ./doc.* -or -regex ./static/screenshot_.* \
	    -or -regex ./static/screenshot-.* ) \
	    -or -name config.default.ini.php" )

.include <bsd.port.mk>
