PORTNAME=	certbot-dns-manager
DISTVERSIONPREFIX=	v
DISTVERSION=	0.1.0
CATEGORIES=	security python
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	joneum@FreeBSD.org
COMMENT=	Certbot DNS plugin for the DNS providers supported by lego
WWW=		https://github.com/sysadmin-labs/certbot-dns-manager

LICENSE=	BSD2CLAUSE
LICENSE_FILE=	${WRKSRC}/LICENSE

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}flit-core>=3.11<5:devel/py-flit-core@${PY_FLAVOR}
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}acme>=2.0,1:security/py-acme@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}certbot>=2.0,1:security/py-certbot@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}configobj>=5.0.6:devel/py-configobj@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}idna>=3.7:dns/py-idna@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}josepy>=1.13:security/py-josepy@${PY_FLAVOR}

USES=		go:1.26+,modules,no_targets python
USE_GITHUB=	yes
GH_ACCOUNT=	sysadmin-labs
USE_PYTHON=	autoplist pep517

GO_MODULE=	github.com/sysadmin-labs/certbot-dns-manager
GO_MOD_DIST=	github

PLIST_FILES=	bin/certbot-dns-manager-helper

post-build:
	cd ${GO_WRKSRC} && ${SETENVI} ${WRK_ENV} ${MAKE_ENV} ${GO_ENV} \
		${GO_CMD} build -mod=vendor -trimpath -buildvcs=false \
		-ldflags '-s -w -X main.version=${DISTVERSION}' \
		-o ${WRKDIR}/certbot-dns-manager-helper ./cmd/certbot-dns-manager-helper

post-install:
	${INSTALL_PROGRAM} ${WRKDIR}/certbot-dns-manager-helper \
		${STAGEDIR}${PREFIX}/bin

.include <bsd.port.mk>
