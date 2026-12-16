PORTNAME=	mailyzer
DISTVERSIONPREFIX=	v
DISTVERSION=	0.1.1
CATEGORIES=	mail python

MAINTAINER=	joneum@FreeBSD.org
COMMENT=	Analyze e-mail headers and check SPF, DKIM, ARC and DMARC
WWW=		https://github.com/sysadmin-labs/mailyzer

LICENSE=	BSD2CLAUSE
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}flit-core>=3.11:devel/py-flit-core@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}authres>=1.2:mail/py-authres@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}dkimpy>=1.1:mail/py-dkimpy@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}dnspython>=2.0:dns/py-dnspython@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}idna>=3:dns/py-idna@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pyspf>=2.0.14:mail/py-pyspf@${PY_FLAVOR}

USES=		python
USE_GITHUB=	yes
GH_ACCOUNT=	sysadmin-labs
USE_PYTHON=	autoplist pep517 pytest

NO_ARCH=	yes

PLIST_FILES=	share/man/man1/mailyzer.1.gz

OPTIONS_DEFINE=	ED25519
OPTIONS_DEFAULT=	ED25519
ED25519_DESC=	Verify DKIM signatures made with Ed25519 keys
ED25519_RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}PyNaCl>0:security/py-pynacl@${PY_FLAVOR}

post-install:
	${INSTALL_MAN} ${WRKSRC}/mailyzer.1 ${STAGEDIR}${PREFIX}/share/man/man1

.include <bsd.port.mk>
