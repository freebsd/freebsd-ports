PORTNAME=	stc
PORTVERSION=	1.6.0
CATEGORIES=	net

MAINTAINER=	kbowling@FreeBSD.org
COMMENT=	Syncthing CLI Tool
WWW=		https://github.com/tenox7/stc

LICENSE=	APACHE20
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		go:1.27+,modules
USE_GITHUB=	yes
GH_ACCOUNT=	tenox7
GH_TUPLE=	\
		dustin:go-humanize:v1.1.0:dustin_go_humanize/vendor/github.com/dustin/go-humanize \
		go-resty:resty:v2.17.2:go_resty_resty_v2/vendor/github.com/go-resty/resty/v2 \
		golang:net:v0.65.0:golang_net/vendor/golang.org/x/net \
		hako:durafmt:5c1018a4e16b:hako_durafmt/vendor/github.com/hako/durafmt

GO_LDFLAGS=	-X main.GitTag=${PORTVERSION}

PLIST_FILES=	bin/stc

post-extract:
	@${CP} ${FILESDIR}/modules.txt ${WRKSRC}/vendor/modules.txt

post-patch:
	@${REINPLACE_CMD} -e 's|"homedir", ""|"homedir", "${LOCALBASE}/etc/syncthing"|' \
		${WRKSRC}/stc.go

.include <bsd.port.mk>
