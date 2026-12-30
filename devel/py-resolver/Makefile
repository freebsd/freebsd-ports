PORTNAME=	resolver
PORTVERSION=	0.2.1
PORTREVISION=	3
CATEGORIES=	devel python
MASTER_SITES=	PYPI
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

MAINTAINER=	ports@FreeBSD.org
COMMENT=	Resolve specially formatted statements to Python objects
WWW=		http://lukearno.com/projects/resolver/

LICENSE=	LGPL21
LICENSE_FILE=	${WRKSRC}/COPYING

DEPRECATED=	Abandoned upstream since 2007, use pkgutil.resolve_name from the Python standard library
EXPIRATION_DATE=2027-01-31

USES=		python
USE_PYTHON=	autoplist distutils
NO_ARCH=	yes

post-patch:
	@${REINPLACE_CMD} 's/license="LGPL",/license="LGPL", zip_safe=False,/' \
		${WRKSRC}/setup.py

.include <bsd.port.mk>
