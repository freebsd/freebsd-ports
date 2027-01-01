PORTNAME=	himalaya
DISTVERSIONPREFIX=	v
DISTVERSION=	3.0.0
CATEGORIES=	mail

MAINTAINER=	longros@FreeBSD.org
COMMENT=	CLI to manage emails
WWW=		https://github.com/pimalaya/himalaya

LICENSE=	Apache-2.0 MIT
LICENSE_COMB=	dual
LICENSE_FILE_Apache-2.0=	${WRKSRC}/LICENSE-APACHE
LICENSE_FILE_MIT=	${WRKSRC}/LICENSE-MIT

USES=		cargo pkgconfig sqlite
USE_GITHUB=	yes
GH_ACCOUNT=	pimalaya

# The default features without "vendored", to use SQLite from ports
CARGO_FEATURES=	--no-default-features gmail imap jmap maildir mbox msgraph \
		pimdir rustls-ring sieve smtp

# tests/pimdir_search.rs fails at random when its tests run in parallel
CARGO_TEST_AFTER_ARGS=	--test-threads=1

PLIST_FILES=	bin/${PORTNAME}

.include <bsd.port.mk>
