PORTNAME=	api-sanity-checker
PORTVERSION=	1.98.7
CATEGORIES=	devel perl5

MAINTAINER=	yudikur245@gmail.com
COMMENT=	Quickly generate sanity tests for the API of a C/C++ shared library
WWW=		https://ispras.linux-foundation.org/index.php/API_Sanity_Autotest

LICENSE=	LGPL20 GPLv2
LICENSE_COMB=	dual
LICENSE_FILE=	${WRKSRC}/LICENSE

RUN_DEPENDS=	${LOCALBASE}/bin/abi-compliance-checker:devel/abi-compliance-checker

USES=		perl5 shebangfix
SHEBANG_FILES=	${PORTNAME}.pl
USE_GITHUB=	yes
GH_ACCOUNT=	lvc

.if defined(MAINTAINER_MODE) || defined(PACKAGE_BUILDING)
BUILD_DEPENDS=	${LOCALBASE}/bin/abi-compliance-checker:devel/abi-compliance-checker
.else
USE_PERL5=	run
.endif
USE_GCC=	yes	# same as devel/elfutils

NO_ARCH=	yes
NO_BUILD=	yes

PLIST_FILES=	bin/${PORTNAME}.pl

PORTDATA=	modules/*
PORTDOCS=	Changelog.html index.html Specialized-Type.html \
		Xml-Descriptor.html

OPTIONS_DEFINE=	DOCS

PICFLAG?=	-fpic

.include <bsd.port.options.mk>

CPPFILT?=	/usr/bin/c++filt
READELF?=	/usr/bin/readelf

post-patch:
	@${REINPLACE_CMD} -E \
		-e 's/gcc([ \])/${CC}\1/' \
		-e 's/g\+\+([ \])/${CXX}\1/' \
		-e 's/ -shared/& ${PICFLAG}/' \
		-e 's|abi-compliance-checker|${LOCALBASE}/bin/&|' \
		${WRKSRC}/${PORTNAME}.pl \
		${WRKSRC}/Makefile.pl \
		${WRKSRC}/modules/Internals/RegTests.pm

do-install:
	${INSTALL_SCRIPT} ${WRKSRC}/${PORTNAME}.pl ${STAGEDIR}${PREFIX}/bin
	@cd ${WRKSRC} && ${COPYTREE_SHARE} modules ${STAGEDIR}${DATADIR} "! -name *\.bak"

do-install-DOCS-on:
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
	${INSTALL_DATA} ${PORTDOCS:S,^,${WRKSRC}/doc/,} ${STAGEDIR}${DOCSDIR}

# XXX: tests fail: ERROR: can't find GCC>=3.0 in PATH
do-test:
	cd ${WRKSRC} && ${PERL} ./${PORTNAME}.pl -test

.include <bsd.port.mk>
