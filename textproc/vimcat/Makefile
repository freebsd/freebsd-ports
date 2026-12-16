PORTNAME=	vimcat
DISTVERSION=	2.0.2
CATEGORIES=	textproc

MAINTAINER=	dteske@FreeBSD.org
COMMENT=	Print files with Vim syntax highlighting

LICENSE=	BSD2CLAUSE
LICENSE_FILE=	${WRKSRC}/LICENSE

RUN_DEPENDS=	vim:editors/vim

USE_GITHUB=	yes
GH_ACCOUNT=	FrauBSD
NO_ARCH=	yes

PLIST_FILES=	bin/vimcat \
		bin/vimcath \
		bin/vimcatn \
		share/man/man1/vimcat.1.gz \
		share/man/man1/vimcath.1.gz \
		share/man/man1/vimcatn.1.gz

.include <bsd.port.mk>
