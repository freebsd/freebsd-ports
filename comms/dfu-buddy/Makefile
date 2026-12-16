PORTNAME=	dfu-buddy
DISTVERSIONPREFIX=	v
DISTVERSION=	0.3.0
PORTREVISION=	1
#PORTREVISION=	1
CATEGORIES=	comms

MAINTAINER=	mr@FreeBSD.org
COMMENT=	DFU Buddy GUI for performing firmware upgrades on embedded devices
WWW=		https://github.com/sourcebox/dfu-buddy

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE.txt

USES=		cargo

# make makeplist > pkg-plist #One has to edit/review the generated plist
# make generate-plist && make check-plist
USE_GITHUB=	yes
GH_ACCOUNT=	sourcebox

# make cargo-crates > Makefile.crates

INSTALL_TARGET=	install-strip

.include <bsd.port.mk>
