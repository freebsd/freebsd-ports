PORTNAME=	hts_engine-API
PORTVERSION=	1.10
PORTREVISION=	1
CATEGORIES=	audio
MASTER_SITES=	SOURCEFORGE \
		https://manpages.debian.org/trixie/htsengine/hts_engine.1.en.gz?/:man
MASTER_SITE_SUBDIR=hts-engine/hts_engine%20API/hts_engine_API-${PORTVERSION}
DISTNAME=	hts_engine_API-${PORTVERSION}
DISTFILES=	${DISTNAME}${EXTRACT_SUFX}
EXTRACT_ONLY=	${DISTNAME}${EXTRACT_SUFX}

PATCH_SITES=	https://github.com/celsius/hts-engine/commit/6ab2c3638658fbe7875ccacebfed0c779753d312.diff?/:upstream \
		https://raw.githubusercontent.com/gentoo/guru/ca6826bcf9ae2c4db22c1845ea677076d991c9c6/dev-libs/hts_engine/files/:gentoo
PATCHFILES=	msd-self-comparison.diff:-p2:upstream \
		hts_engine-1.10-musl.patch:-p1:gentoo

MAINTAINER=	tomason510@gmail.com
COMMENT=	HMM-based speech synthesis system (HTS) engine and API
WWW=		https://hts-engine.sourceforge.net/

LICENSE=	BSD3CLAUSE

USES=		autoreconf
GNU_CONFIGURE=	yes
INSTALL_TARGET=	install-strip
USE_LDCONFIG=	yes

OPTIONS_DEFINE=	MANPAGES
OPTIONS_SUB=	yes
MANPAGES_DESC=	Install Debian's manual page (GPLv2+)
MANPAGES_DISTFILES=	htsengine-1.10-7-hts_engine.1:man
MANPAGES_EXTRA_PATCHES=	${PATCHDIR}/extra-patch-hts_engine.1

.include <bsd.port.options.mk>

.if ${PORT_OPTIONS:MMANPAGES}
LICENSE+=	GPLv2+
LICENSE_COMB=	multi
.endif

post-extract-MANPAGES-on:
	${CP} ${DISTDIR}/htsengine-1.10-7-hts_engine.1 ${WRKSRC}/hts_engine.1

post-install-MANPAGES-on:
	${INSTALL_MAN} ${WRKSRC}/hts_engine.1 ${STAGEDIR}${PREFIX}/share/man/man1

post-install:
	${MKDIR} ${STAGEDIR}${DOCSDIR}
	${INSTALL_MAN} ${WRKSRC}/AUTHORS   ${STAGEDIR}${DOCSDIR}
	${INSTALL_MAN} ${WRKSRC}/COPYING   ${STAGEDIR}${DOCSDIR}
	${INSTALL_MAN} ${WRKSRC}/ChangeLog ${STAGEDIR}${DOCSDIR}
	${INSTALL_MAN} ${WRKSRC}/INSTALL   ${STAGEDIR}${DOCSDIR}
	${INSTALL_MAN} ${WRKSRC}/NEWS      ${STAGEDIR}${DOCSDIR}
	${INSTALL_MAN} ${WRKSRC}/README    ${STAGEDIR}${DOCSDIR}

.include <bsd.port.mk>
