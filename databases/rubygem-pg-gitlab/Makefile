PORTNAME=	pg
PORTVERSION=	1.6.3
CATEGORIES=	databases rubygems
MASTER_SITES=	RG
PKGNAMESUFFIX=	-gitlab

MAINTAINER=	mfechner@FreeBSD.org
COMMENT=	Ruby interface to PostgreSQL library
WWW=		https://github.com/ged/ruby-pg

LICENSE=	BSD-2-Clause Ruby
LICENSE_COMB=	dual
LICENSE_FILE_BSD-2-Clause=${WRKSRC}/BSDL
LICENSE_FILE_Ruby=	${WRKSRC}/LICENSE

USES=		gem pgsql

CONFIGURE_ARGS=	--with-pgsql-include-dir=`${PG_CONFIG} --includedir` \
		--with-pgsql-lib-dir=`${PG_CONFIG} --libdir`
PG_CONFIG=	${LOCALBASE}/bin/pg_config

PORTSCOUT=	limit:^1\.6\.

.include <bsd.port.mk>
