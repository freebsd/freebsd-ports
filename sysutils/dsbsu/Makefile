PORTNAME=	dsbsu
PORTVERSION=	0.2.20240713
CATEGORIES=	sysutils

MAINTAINER=	mk@nic-nac-project.org
COMMENT=	Qt frontend to su(1)
WWW=		https://github.com/mrclksr/DSBSu

LICENSE=	BSD2CLAUSE
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		cmake compiler:c++17-lang gl qt:6 tar:tgz xorg
USE_GITHUB=	yes
GH_ACCOUNT=	mrclksr
GH_PROJECT=	DSBSu
GH_TAGNAME=	d4e2ad7

USE_GL=		gl
USE_QT=		base tools

post-patch:
	@${REINPLACE_CMD} -e 's|man/man1|share/man/man1|' ${WRKSRC}/CMakeLists.txt

.include <bsd.port.mk>
