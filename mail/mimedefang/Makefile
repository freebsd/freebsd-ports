PORTNAME=	mimedefang
DISTVERSION=	3.8.1
CATEGORIES=	mail
MASTER_SITES=	https://mimedefang.org/releases/ \
		https://github.com/The-McGrail-Foundation/MIMEDefang/releases/download/v${DISTVERSION}/
DISTNAME=	Mail-MIMEDefang-${DISTVERSION}

MAINTAINER=	m.tsatsenko@gmail.com
COMMENT=	Milter based anti-spam and anti-virus filtering program
WWW=		https://www.mimedefang.org/

LICENSE=	GPLv2

BUILD_RUN_DEPENDS=	\
	p5-MIME-Tools>=5.417:mail/p5-MIME-Tools \
	p5-Mail-Tools>=0:mail/p5-Mail-Tools \
	p5-Net-DNS>=0:dns/p5-Net-DNS \
	spamassassin>=3.0:mail/spamassassin

USES=		cpe perl5 shebangfix
SHEBANG_FILES=	script/mimedefang-test-mail
GNU_CONFIGURE=	yes
GNU_CONFIGURE_MANPREFIX=${PREFIX}/share
CONFIGURE_ARGS+=	--sysconfdir=${PREFIX}/etc \
			--with-confsubdir=mimedefang \
			--with-user=${MIMEDEFANG_USER} \
			--with-spooldir=${SPOOLDIR} \
			--with-quarantinedir=${QUARANTINEDIR} \
			--prefix=${PREFIX}
CONFIGURE_ENV+=		PERL=${PERL}

SUB_FILES=	pkg-message

PLIST_SUB+=	USER="${MIMEDEFANG_USER}" \
		GROUP="${MIMEDEFANG_GROUP}" \
		MIMEDEFANG_RUNDIR="${SPOOLDIR}" \
		MIMEDEFANG_QUARANTINEDIR="${QUARANTINEDIR}"

MIMEDEFANG_USER?=	mailnull
MIMEDEFANG_GROUP?=	mailnull
SPOOLDIR?=		/var/spool/MIMEDefang
QUARANTINEDIR?=		/var/spool/MD-Quarantine

OPTIONS_DEFINE=	CLAMAV DOCS EXAMPLES
OPTIONS_DEFAULT=	CLAMAV

CLAMAV_DESC=	Enable Clamav

CLAMAV_BUILD_RUN_DEPENDS=	clamscan:security/clamav
CLAMAV_CONFIGURE_ENABLE=	antivirus clamav clamd

.include <bsd.port.options.mk>

.include "${PORTSDIR}/mail/sendmail/bsd.milter.mk"

CONFIGURE_ARGS+=	--with-milterinc=${MILTERBASE}/include --with-milterlib=${MILTERBASE}/lib

post-patch:
	@${REINPLACE_CMD} -e '/fgrep -e/d' ${WRKSRC}/configure

# Makefile installs the Perl modules to PERLVENDORLIB unless SITE_PERL exists
pre-install:
	@${MKDIR} ${STAGEDIR}${PREFIX}/${SITE_PERL_REL}

post-install:
	@${REINPLACE_CMD} -e 's,%%CHMOD%%,${CHMOD},g' ${WRKSRC}/examples/init-script
	${INSTALL_SCRIPT} ${WRKSRC}/examples/init-script ${STAGEDIR}${PREFIX}/etc/rc.d/mimedefang

post-install-DOCS-on:
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
	${INSTALL_DATA} ${WRKSRC}/README* ${STAGEDIR}${DOCSDIR}/

post-install-EXAMPLES-on:
	@${MKDIR} ${STAGEDIR}${EXAMPLESDIR}
	@cd ${WRKSRC}/examples/ && ${INSTALL_DATA} README.md \
		example-filter-with-async-checks example-filter-with-ml \
		stream-by-domain-filter suggested-minimum-filter-for-windows-clients \
		${STAGEDIR}${EXAMPLESDIR}/

.include <bsd.port.mk>
