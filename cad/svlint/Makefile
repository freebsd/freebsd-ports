PORTNAME=	svlint
DISTVERSIONPREFIX=	v
DISTVERSION=	0.9.5
PORTREVISION=	10
CATEGORIES=	cad devel

MAINTAINER=	yuri@FreeBSD.org
COMMENT=	SystemVerilog linter
WWW=		https://github.com/dalance/svlint

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		cargo

USE_GITHUB=	yes
GH_ACCOUNT=	dalance

PLIST_FILES=	bin/${PORTNAME} \
		bin/mdgen

.include <bsd.port.mk>
