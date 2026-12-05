PORTNAME=	groonga-normalizer-mysql
#DISTVERIONPREFIX=	v
DISTVERSION=	1.3.1
CATEGORIES=	databases textproc
MASTER_SITES=	https://github.com/groonga/${PORTNAME}/releases/download/v${DISTVERSION}/

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	MySQL compatible normalizer plugin for Groonga
WWW=		https://github.com/groonga/groonga-normalizer-mysql

LICENSE=	GPL-2.0-only LGPL-2.0-only
LICENSE_COMB=	multi
LICENSE_FILE-LGPL-2.0-only=	${WRKSRC}/doc/text/lgpl-2.0.txt

LIB_DEPENDS=	libgroonga.so:textproc/groonga

USES=		cmake

PLIST_FILES=	lib/groonga/plugins/normalizers/mysql.so \
		libdata/pkgconfig/groonga-normalizer-mysql.pc

.include <bsd.port.mk>
