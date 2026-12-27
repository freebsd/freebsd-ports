PORTNAME=	wego
DISTVERSION=	3.0.1
CATEGORIES=	misc

MAINTAINER=	pkubaj@FreeBSD.org
COMMENT=	Weather client for the terminal
WWW=		https://github.com/schachmat/wego

LICENSE=	ISCL
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		go:1.27+,modules
USE_GITHUB=	yes
GH_ACCOUNT=	schachmat
GH_TUPLE=	\
		mattn:go-colorable:v0.1.16:mattn_go_colorable/vendor/github.com/mattn/go-colorable \
		mattn:go-runewidth:v0.0.33:mattn_go_runewidth/vendor/github.com/mattn/go-runewidth \
		muesli:mango:v0.2.0:muesli_mango/vendor/github.com/muesli/mango \
		muesli:roff:v0.1.0:muesli_roff/vendor/github.com/muesli/roff \
		clipperhouse:uax29:v2.2.0:clipperhouse_uax29/vendor/github.com/clipperhouse/uax29/v2 \
		mattn:go-isatty:v0.0.20:mattn_go_isatty/vendor/github.com/mattn/go-isatty \
		golang:sys:v0.29.0:golang_sys/vendor/golang.org/x/sys

PLIST_FILES=	bin/${PORTNAME} \
		share/man/man1/${PORTNAME}.1.gz

post-extract:
	@${CP} ${FILESDIR}/modules.txt ${WRKSRC}/vendor

post-install:
	${STAGEDIR}${PREFIX}/bin/wego --man > ${STAGEDIR}${PREFIX}/share/man/man1/${PORTNAME}.1

.include <bsd.port.mk>
