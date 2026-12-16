PORTNAME=	age
DISTVERSIONPREFIX=	v
DISTVERSION=	1.4.0
PORTREVISION=	2
CATEGORIES=	security

MAINTAINER=	bofh@FreeBSD.org
COMMENT=	Simple, modern and secure file encryption tool
WWW=		https://github.com/FiloSottile/age

LICENSE=	BSD-3-Clause
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		go:1.27+,modules

GO_MODULE=	filippo.io/age
GO_TARGET=	./cmd/age \
		./cmd/age-inspect \
		./cmd/age-keygen \
		./cmd/age-plugin-batchpass
GO_BUILDFLAGS=	-ldflags="-X main.Version=v${DISTVERSION}"

PLIST_FILES=	bin/age \
		bin/age-inspect \
		bin/age-keygen \
		bin/age-plugin-batchpass \
		share/man/man1/age-inspect.1.gz \
		share/man/man1/age-keygen.1.gz \
		share/man/man1/age-plugin-batchpass.1.gz \
		share/man/man1/age.1.gz

post-install:
	${INSTALL_MAN} ${WRKSRC}/doc/*.1 ${STAGEDIR}${PREFIX}/share/man/man1/

.include <bsd.port.mk>
