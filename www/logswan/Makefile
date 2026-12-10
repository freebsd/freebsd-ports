PORTNAME=	logswan
DISTVERSION=	2.1.18
CATEGORIES=	www
MASTER_SITES=	https://github.com/fcambus/logswan/releases/download/${DISTVERSION}/

MAINTAINER=	otis@FreeBSD.org
COMMENT=	Fast Web log analyzer
WWW=		https://www.logswan.org

LICENSE=	BSD-2-Clause

LIB_DEPENDS=	libjansson.so:devel/jansson \
		libmaxminddb.so:net/libmaxminddb

USES=		cmake compiler:c11

PLIST_FILES=	bin/${PORTNAME} \
		share/man/man1/${PORTNAME}.1.gz

.include <bsd.port.mk>
