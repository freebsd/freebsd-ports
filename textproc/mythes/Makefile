PORTNAME=	mythes
PORTVERSION=	1.2.7
CATEGORIES=	textproc
MASTER_SITES=	https://github.com/hunspell/mythes/releases/download/v${PORTVERSION}/
DIST_SUBDIR=	${PORTNAME}

MAINTAINER=	office@FreeBSD.org
COMMENT=	Simple thesaurus library
WWW=		https://hunspell.github.io/

LICENSE=	BSD3CLAUSE
LICENSE_FILE=	${WRKSRC}/COPYING

LIB_DEPENDS=	libhunspell-1.7.so:textproc/hunspell

USES=		compiler:c++11-lib libtool perl5 pkgconfig shebangfix tar:xz
USE_LDCONFIG=	yes
USE_PERL5=	run
SHEBANG_FILES=	th_gen_idx.pl
GNU_CONFIGURE=	yes
INSTALL_TARGET=	install-strip

PLIST_SUB=	SHLIB_VER=${PORTVERSION:R}

.include <bsd.port.mk>
