PORTNAME=	witr
DISTVERSIONPREFIX=	v
DISTVERSION=	0.4.0
CATEGORIES=	sysutils

MAINTAINER=	gaod@hychen.org
COMMENT=	Witr (why-is-this-running)
WWW=		https://github.com/pranshuparmar/witr

LICENSE=	APACHE20
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		go:modules
USE_GITHUB=	yes
GH_ACCOUNT=	pranshuparmar
GH_PROJECT=	witr

GH_TUPLE=	charmbracelet:bubbles:v2.2.2:charmbracelet_bubbles_v2/vendor/charm.land/bubbles/v2 \
		charmbracelet:bubbletea:v2.2.0:charmbracelet_bubbletea_v2/vendor/charm.land/bubbletea/v2 \
		charmbracelet:colorprofile:v0.4.3:charmbracelet_colorprofile/vendor/github.com/charmbracelet/colorprofile \
		charmbracelet:lipgloss:v2.1.1:charmbracelet_lipgloss_v2/vendor/charm.land/lipgloss/v2 \
		charmbracelet:ultraviolet:6b8d4baf91b4:charmbracelet_ultraviolet/vendor/github.com/charmbracelet/ultraviolet \
		charmbracelet:x:ansi/v0.12.0:charmbracelet_x_ansi \
		charmbracelet:x:term/v0.2.2:charmbracelet_x_term/vendor/github.com/charmbracelet/x \
		charmbracelet:x:termios/v0.1.1:charmbracelet_x_termios \
		charmbracelet:x:windows/v0.2.2:charmbracelet_x_windows \
		clipperhouse:displaywidth:v0.11.0:clipperhouse_displaywidth/vendor/github.com/clipperhouse/displaywidth \
		clipperhouse:uax29:v2.7.0:clipperhouse_uax29_v2/vendor/github.com/clipperhouse/uax29/v2 \
		coreos:go-systemd:v22.7.0:coreos_go_systemd_v22/vendor/github.com/coreos/go-systemd/v22 \
		cpuguy83:go-md2man:v2.0.7:cpuguy83_go_md2man_v2/vendor/github.com/cpuguy83/go-md2man/v2 \
		godbus:dbus:v5.2.4:godbus_dbus_v5/vendor/github.com/godbus/dbus/v5 \
		golang:sync:v0.25.0:golang_sync/vendor/golang.org/x/sync \
		golang:sys:v0.50.0:golang_sys/vendor/golang.org/x/sys \
		inconshreveable:mousetrap:v1.1.0:inconshreveable_mousetrap/vendor/github.com/inconshreveable/mousetrap \
		lucasb-eyer:go-colorful:v1.4.1:lucasb_eyer_go_colorful/vendor/github.com/lucasb-eyer/go-colorful \
		mattn:go-isatty:v0.0.24:mattn_go_isatty/vendor/github.com/mattn/go-isatty \
		mattn:go-runewidth:v0.0.31:mattn_go_runewidth/vendor/github.com/mattn/go-runewidth \
		muesli:cancelreader:v0.2.2:muesli_cancelreader/vendor/github.com/muesli/cancelreader \
		muesli:reflow:83f637991171:muesli_reflow/vendor/github.com/muesli/reflow \
		rivo:uniseg:3a370411ca06:rivo_uniseg/vendor/github.com/rivo/uniseg \
		russross:blackfriday:v2.1.0:russross_blackfriday_v2/vendor/github.com/russross/blackfriday/v2 \
		spf13:cobra:v1.10.2:spf13_cobra/vendor/github.com/spf13/cobra \
		spf13:pflag:v1.0.10:spf13_pflag/vendor/github.com/spf13/pflag \
		xo:terminfo:v1.0.0:xo_terminfo/vendor/github.com/xo/terminfo \
		yaml:go-yaml:v3.0.4:yaml_go_yaml/vendor/go.yaml.in/yaml/v3

GO_TARGET=	./cmd/${PORTNAME}
GO_BUILDFLAGS=	-ldflags "\
		-X main.version=${DISTVERSIONPREFIX}${DISTVERSION} \
		-X main.commit=${DISTVERSIONPREFIX}${DISTVERSION} \
		-X main.buildDate=2026-12-06"
GO_TESTFLAGS=	-skip TestLockedFilesOfSelf # skip failing tests, see upstream issue #277
PLIST_FILES=	bin/witr \
		share/man/man1/witr.1.gz

post-extract:
	@${RM} -r ${WRKSRC}/vendor/github.com/charmbracelet/x/ansi
	@${RLN} ${WRKSRC_charmbracelet_x_ansi}/ansi ${WRKSRC}/vendor/github.com/charmbracelet/x/ansi
	@${RM} -r ${WRKSRC}/vendor/github.com/charmbracelet/x/termios
	@${RLN} ${WRKSRC_charmbracelet_x_termios}/termios ${WRKSRC}/vendor/github.com/charmbracelet/x/termios
	@${RM} -r ${WRKSRC}/vendor/github.com/charmbracelet/x/windows
	@${RLN} ${WRKSRC_charmbracelet_x_windows}/windows ${WRKSRC}/vendor/github.com/charmbracelet/x/windows

do-install:
		${INSTALL_PROGRAM} ${WRKDIR}/bin/witr ${STAGEDIR}${PREFIX}/bin/
		${INSTALL_MAN} ${WRKSRC}/docs/cli/witr.1 ${STAGEDIR}${PREFIX}/share/man/man1/

.include <bsd.port.mk>
