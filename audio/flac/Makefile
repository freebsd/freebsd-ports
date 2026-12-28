PORTNAME=	flac
DISTVERSION=	1.5.0
PORTREVISION=	1
PORTEPOCH=	1
CATEGORIES=	audio
MASTER_SITES=	https://downloads.xiph.org/releases/flac/ \
		https://github.com/xiph/flac/releases/download/${DISTVERSION}/

MAINTAINER=	naddy@FreeBSD.org
COMMENT=	Free lossless audio codec
WWW=		https://www.xiph.org/flac/

LICENSE=	BSD-3-Clause GFDL GPL-2.0-only LGPL-2.1-only
LICENSE_COMB=	multi
LICENSE_FILE_BSD-3-Clause=	${WRKSRC}/COPYING.Xiph
LICENSE_FILE_GFDL=		${WRKSRC}/COPYING.FDL
LICENSE_FILE_GPL-2.0-only=	${WRKSRC}/COPYING.GPL
LICENSE_FILE_LGPL-2.1-only=	${WRKSRC}/COPYING.LGPL

LIB_DEPENDS=	libogg.so:audio/libogg

USES=		compiler:c11 cpe iconv libtool pkgconfig tar:xz
USE_LDCONFIG=	yes

CPE_VENDOR=	flac_project

USE_LDCONFIG=	yes
GNU_CONFIGURE=	yes
CONFIGURE_ARGS=	--enable-static \
		--with-ogg="${LOCALBASE}" \
		--disable-doxygen-docs \
		--disable-thorough-tests
INSTALL_TARGET=	install-strip
TEST_TARGET=	check

OPTIONS_DEFINE=	DOCS

.include <bsd.port.pre.mk>

# test_libFLAC:
# "iterator claims file is writable when tester thinks it should not be"
.if ${UID} == 0
do-test:
	@${ECHO_MSG} "The tests cannot be run as root, skipping."
.endif

.include <bsd.port.post.mk>
