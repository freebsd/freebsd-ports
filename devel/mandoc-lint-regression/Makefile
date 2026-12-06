PORTNAME=	mandoc-lint-regression
DISTVERSION=	2.11
CATEGORIES=	devel
MASTER_SITES=	https://wolfram.schneider.org/src/${PORTNAME}/

MAINTAINER=	wosch@FreeBSD.org
COMMENT=	Show manual page linter changes per Git commit
WWW=		https://wolfram.schneider.org/src/mandoc-lint-regression/

LICENSE=	BSD2CLAUSE

RUN_DEPENDS=	git:devel/git

USES=		tar:tgz

NO_ARCH=	yes
NO_BUILD=	yes

PLIST_FILES=	bin/${PORTNAME} \
		share/man/man1/${PORTNAME}.1.gz

do-install:
	${INSTALL_SCRIPT} ${WRKSRC}/${PORTNAME}.sh ${STAGEDIR}${PREFIX}/bin/${PORTNAME}
	${INSTALL_MAN} ${WRKSRC}/${PORTNAME}.1 ${STAGEDIR}${PREFIX}/share/man/man1

.include <bsd.port.mk>
