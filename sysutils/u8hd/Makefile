PORTNAME=	u8hd
DISTVERSIONPREFIX=	v
DISTVERSION=	1.3
PORTREVISION=	0
CATEGORIES=	sysutils

MAINTAINER=	ume@FreeBSD.org
COMMENT=	UTF-8 hex dump utility
WWW=		https://github.com/belgianbeer/u8hd

LICENSE=	BSD2CLAUSE
LICENSE_FILE=	${WRKSRC}/LICENSE

OPTIONS_DEFINE=		MANPAGES_JA
OPTIONS_DEFAULT=	MANPAGES_JA
MANPAGES_JA_DESC=	Build and/or install japanese manual pages

USE_GITHUB=	yes
GH_ACCOUNT=	belgianbeer

PLIST_FILES=	bin/u8hd \
		share/man/man1/u8hd.1.gz

.include <bsd.port.options.mk>

.if ${PORT_OPTIONS:MMANPAGES_JA}
INSTALL_TARGET=	install install-jman
PLIST_FILES+=	share/man/ja/man1/u8hd.1.gz
.endif

.include <bsd.port.mk>
