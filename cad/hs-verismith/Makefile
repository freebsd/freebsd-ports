PORTNAME=	verismith
DISTVERSION=	1.1.0
PORTREVISION=	4
CATEGORIES=	cad haskell

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	Random verilog generation and simulator testing
WWW=		https://hackage.haskell.org/package/verismith/ \
		https://github.com/ymherklotz/verismith/

LICENSE=	GPLv3
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		cabal

PORTSCOUT=	limit:^.*[0-9]\.[0-9] # prevent fpga20

BUILD_ARGS=	--allow-newer=verismith:filepath

.include <bsd.port.mk>
