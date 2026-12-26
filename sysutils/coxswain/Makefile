PORTNAME=	coxswain
DISTVERSIONPREFIX=	v
DISTVERSION=	3.1.0
CATEGORIES=	sysutils

MAINTAINER=	michael.w.olesen@gmail.com
COMMENT=	Two-panel file manager for the terminal, Norton Commander style
WWW=		https://github.com/mwo-dk/coxswain

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

LIB_DEPENDS=	libonig.so:devel/oniguruma

USES=		cargo
USE_GITHUB=	yes
GH_ACCOUNT=	mwo-dk
USE_RC_SUBR=	coxswain_index

CARGO_BUILD_ARGS=	--package coxswain
CARGO_INSTALL_PATH=	crates/coxswain
CARGO_TEST_ARGS=	--package coxswain-core --package coxswain

PLIST_FILES=	bin/cox \
		bin/coxswain \
		share/man/man1/coxswain.1.gz

OPTIONS_DEFINE=	SQL
OPTIONS_DEFAULT=	SQL
SQL_DESC=	SQL over Parquet and CSV files (built-in DuckDB; about 8 GB to build)
SQL_VARS=	CARGO_FEATURES+=sql

post-install:
	${INSTALL_MAN} ${WRKSRC}/crates/coxswain/coxswain.1 \
		${STAGEDIR}${PREFIX}/share/man/man1

.include <bsd.port.mk>
