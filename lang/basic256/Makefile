PORTNAME=	basic256
DISTVERSIONPREFIX=	v
DISTVERSION=	2.3.3
CATEGORIES=	lang

MAINTAINER=	fernape@FreeBSD.org
COMMENT=	Easy to use BASIC language and IDE for education
WWW=		https://www.basic256.org

LICENSE=	GPLv3+

BUILD_DEPENDS=	flex:textproc/flex

USES=		bison cmake compiler:c++17-lang qt:6

USE_GITHUB=	yes
GH_ACCOUNT=	uglymike17

USE_QT=		base multimedia serialport speech tools:build

OPTIONS_DEFINE=		EXAMPLES NLS
OPTIONS_DEFAULT=	EXAMPLES NLS
OPTIONS_SUB=		yes

#MAKE_JOBS_UNSAFE=	yes

post-install:
	@${MKDIR} ${STAGEDIR}${PREFIX}/lib/basic256
	${INSTALL_DATA} ${WRKSRC}/Modules/*.kbs ${STAGEDIR}${PREFIX}/lib/basic256

post-install-EXAMPLES-on:
	@${MKDIR} ${STAGEDIR}${DATADIR}/Examples
	cd ${WRKSRC}/Examples && ${COPYTREE_SHARE} . ${STAGEDIR}${DATADIR}/Examples

post-install-NLS-on:
	@${MKDIR} ${STAGEDIR}${DATADIR}
	${INSTALL_DATA} ${WRKSRC}/Translations/*.qm ${STAGEDIR}${DATADIR}

.include <bsd.port.mk>
