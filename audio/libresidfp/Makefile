PORTNAME=	libresidfp
DISTVERSION=	1.3.0
CATEGORIES=	audio
MASTER_SITES=	https://github.com/libsidplayfp/${PORTNAME}/releases/download/v${DISTVERSION}/

MAINTAINER=	multimedia@FreeBSD.org
COMMENT=	Reverse engineered software emulation of MOS6581/8580 SID chip
WWW=		https://github.com/libsidplayfp/libresidfp

LICENSE=	GPL-2.0-or-later
LICENSE_FILE=	${WRKSRC}/COPYING

USES=		compiler:c++23-lang libtool
USE_LDCONFIG=	yes

GNU_CONFIGURE=	yes
CONFIGURE_ARGS=	--disable-static
CONFIGURE_ENV=	ac_cv_prog_HAVE_DOXYGEN=false

INSTALL_TARGET=	install-strip
TEST_TARGET=	check

# For tests. Main build links to -lpthread without this.
LDFLAGS+=	-lpthread

.include <bsd.port.mk>
