PORTNAME=	hax
DISTVERSION=	0.8.0
CATEGORIES=	misc devel
MASTER_SITES=	https://github.com/OleksandrChekhovskyi/${PORTNAME}/releases/download/v${DISTVERSION}/

MAINTAINER=	eac@ewencrawford.com
COMMENT=	Minimalist, terminal-native coding agent written in C
WWW=		https://usehax.dev

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

LIB_DEPENDS=	libcurl.so:ftp/curl \
		libjansson.so:devel/jansson
TEST_DEPENDS=	tmux:sysutils/tmux

USES=		meson pkgconfig tar:xz

PLIST_FILES=	bin/hax \
		share/man/man1/hax.1.gz \
		share/man/man5/hax-config.5.gz \
		share/man/man5/hax-sessions.5.gz \
		share/man/man7/hax-providers.7.gz

OPTIONS_DEFINE=		FZF
OPTIONS_DEFAULT=	FZF

FZF_DESC=		Enable interactive @file completion via fzf
FZF_RUN_DEPENDS=	fzf:textproc/fzf

.include <bsd.port.mk>
