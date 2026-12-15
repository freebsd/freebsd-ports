PORTNAME=	bat
DISTVERSIONPREFIX=	v
DISTVERSION=	0.27.0
PORTREVISION=	1
CATEGORIES=	textproc

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	Clone of cat with syntax highlighting
WWW=		https://github.com/sharkdp/bat

LICENSE=       Apache-2.0 LGPL-3.0-or-later MIT
LICENSE_COMB=  multi
LICENSE_FILE_Apache-2.0=       ${WRKSRC}/LICENSE-APACHE
LICENSE_FILE_MIT=      ${WRKSRC}/LICENSE-MIT
LICENSE_FILE_LGPL-3.0-or-later=        ${CARGO_VENDOR_DIR}/ansi_colours-1.2.3/LICENSE

LIB_DEPENDS=	libgit2.so:devel/libgit2 \
		libonig.so:devel/oniguruma
TEST_DEPENDS=	bash:shells/bash

USES=		cargo cpe
CPE_VENDOR=	${PORTNAME}_project
USE_GITHUB=	yes
GH_ACCOUNT=	sharkdp

PLIST_FILES=	bin/bat \
		share/zsh/site-functions/_bat \
		share/man/man1/bat.1.gz

post-install:
	${FIND} ${WRKDIR}/target -name "bat.1" -exec ${CP} {} ${WRKSRC}/doc/bat.1 \;
	${FIND} ${WRKDIR}/target -name "bat.zsh" -exec ${CP} {} ${WRKSRC}/doc/bat.zsh \;
	${INSTALL_MAN} ${WRKSRC}/doc/bat.1 ${STAGEDIR}${PREFIX}/share/man/man1
	${MKDIR} ${STAGEDIR}${PREFIX}/share/zsh/site-functions
	${INSTALL_DATA} ${WRKSRC}/doc/bat.zsh ${STAGEDIR}${PREFIX}/share/zsh/site-functions/_bat

.include <bsd.port.mk>
