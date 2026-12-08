PORTNAME=	murex
DISTVERSIONPREFIX=	v
DISTVERSION=	7.4.2002
PORTREVISION=	1
CATEGORIES=	shells

MAINTAINER=	ports@FreeBSD.org
COMMENT=	Shell designed for greater commandline productivity and safer shell scripts
WWW=		https://murex.rocks

LICENSE=	GPLv2
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		go:modules

_BUILD_DATE=	$$(date -u '+%Y-%m-%dT%H:%M:%SZ')

GO_LDFLAGS=	-X github.com/lmorg/murex/app.buildDate='${_BUILD_DATE}' \
		-X github.com/lmorg/murex/app.branch=${DISTVERSIONFULL}

USE_GITHUB=	yes
GH_ACCOUNT=	lmorg
GH_TUPLE=	Knetic:govaluate:v3.0.0:knetic_govaluate/vendor/github.com/Knetic/govaluate \
		abesto:sexp:v0.0.1:abesto_sexp/vendor/github.com/abesto/sexp \
		boombuler:barcode:v1.1.0:boombuler_barcode/vendor/github.com/boombuler/barcode \
		clbanning:mxj:v2.7.0:clbanning_mxj_v2/vendor/github.com/clbanning/mxj/v2 \
		clipperhouse:uax29:v2.7.0:clipperhouse_uax29_v2/vendor/github.com/clipperhouse/uax29/v2 \
		creack:pty:v1.1.24:creack_pty/vendor/github.com/creack/pty \
		disintegration:imaging:v1.6.2:disintegration_imaging/vendor/github.com/disintegration/imaging \
		dustin:go-humanize:v1.1.0:dustin_go_humanize/vendor/github.com/dustin/go-humanize \
		eliukblau:pixterm:v1.3.3:eliukblau_pixterm/vendor/github.com/eliukblau/pixterm \
		fsnotify:fsnotify:v1.10.1:fsnotify_fsnotify/vendor/github.com/fsnotify/fsnotify \
		go-yaml:yaml:v3.0.1:go_yaml_yaml/vendor/gopkg.in/yaml.v3 \
		golang:image:v0.48.0:golang_image/vendor/golang.org/x/image \
		golang:mod:v0.42.0:golang_mod/vendor/golang.org/x/mod \
		golang:sync:v0.25.0:golang_sync/vendor/golang.org/x/sync \
		golang:sys:v0.50.0:golang_sys/vendor/golang.org/x/sys \
		golang:text:v0.44.0:golang_text/vendor/golang.org/x/text \
		golang:tools:v0.52.0:golang_tools/vendor/golang.org/x/tools \
		google:uuid:v1.6.0:google_uuid/vendor/github.com/google/uuid \
		hashicorp:hcl:v1.0.0:hashicorp_hcl/vendor/github.com/hashicorp/hcl \
		lmorg:apachelogs:e5f3eae677ad:lmorg_apachelogs/vendor/github.com/lmorg/apachelogs \
		lmorg:readline:v4.3.0:lmorg_readline_v4/vendor/github.com/lmorg/readline/v4 \
		lucasb-eyer:go-colorful:v1.4.1:lucasb_eyer_go_colorful/vendor/github.com/lucasb-eyer/go-colorful \
		mattn:go-isatty:v0.0.24:mattn_go_isatty/vendor/github.com/mattn/go-isatty \
		mattn:go-runewidth:v0.0.31:mattn_go_runewidth/vendor/github.com/mattn/go-runewidth \
		mattn:go-sqlite3:v1.14.53:mattn_go_sqlite3/vendor/github.com/mattn/go-sqlite3 \
		ncruces:go-strftime:v1.1.0:ncruces_go_strftime/vendor/github.com/ncruces/go-strftime \
		pelletier:go-toml:v1.9.5:pelletier_go_toml/vendor/github.com/pelletier/go-toml \
		phayes:permbits:39d7c581d2ee:phayes_permbits/vendor/github.com/phayes/permbits \
		remyoudompheng:bigfft:24d4a6f8daec:remyoudompheng_bigfft/vendor/github.com/remyoudompheng/bigfft \
		stretchr:testify:v1.11.1:stretchr_testify/vendor/github.com/stretchr/testify
USE_GITLAB=	nodefault
GL_TUPLE=	cznic:libc:547d2e4ae37d7679ecc233703a1a61436e955a6b:cznic_libc/vendor/modernc.org/libc \
		cznic:mathutil:28129eec384c30a304561c3c8779e4bb29cbff12:cznic_mathutil/vendor/modernc.org/mathutil \
		cznic:memory:bb3d99379ed7361ae4c08f11c2876aef046c2a18:cznic_memory/vendor/modernc.org/memory \
		cznic:sqlite:d04d243c4dfdb9f9fb19bd1c0c8c37d3923f0589:cznic_sqlite/vendor/modernc.org/sqlite

SUB_FILES=	pkg-message

OPTIONS_DEFINE=	DOCS EXAMPLES

post-patch:
	${CP} ${FILESDIR}/modules.txt ${WRKSRC}/vendor

post-install-DOCS-on:
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
	cd ${WRKSRC}/docs && \
		${COPYTREE_SHARE} . ${STAGEDIR}${DOCSDIR}

post-install-EXAMPLES-on:
	@${MKDIR} ${STAGEDIR}${EXAMPLESDIR}
	${INSTALL_DATA} ${WRKSRC}/examples/*.mx \
		${STAGEDIR}${EXAMPLESDIR}

.include <bsd.port.mk>
