PORTNAME=	hax
DISTVERSIONPREFIX=	v
DISTVERSION=	0.7.0
CATEGORIES=	misc devel

MAINTAINER=	eac@ewencrawford.com
COMMENT=	Minimalist, terminal-native coding agent written in C
WWW=		https://usehax.dev

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

LIB_DEPENDS=	libcurl.so:ftp/curl \
		libjansson.so:devel/jansson
TEST_DEPENDS=	tmux:sysutils/tmux

USES=		meson pkgconfig python:build

USE_GITHUB=	yes
GH_ACCOUNT=	OleksandrChekhovskyi

BINARY_ALIAS=	python3=${PYTHON_CMD}

PLIST_FILES=	bin/hax \
		share/man/man1/hax.1.gz \
		share/man/man5/hax-config.5.gz \
		share/man/man5/hax-sessions.5.gz \
		share/man/man7/hax-providers.7.gz

.include <bsd.port.mk>
