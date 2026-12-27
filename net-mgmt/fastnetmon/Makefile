PORTNAME=	fastnetmon
DISTVERSIONPREFIX=	v
DISTVERSION=	1.2.10
CATEGORIES=	net-mgmt security

MAINTAINER=	farrokhi@FreeBSD.org
COMMENT=	Very fast DDoS analyzer with sflow/netflow/mirror support
WWW=		https://fastnetmon.com

LICENSE=	GPLv2
LICENSE_FILE=	${WRKSRC}/../LICENSE

BROKEN_armv6=	does not build: invokes x86 assembler
BROKEN_armv7=	does not build: invokes x86 assembler

LIB_DEPENDS=	libabsl_base.so:devel/abseil \
		libboost_regex.so:devel/boost-libs \
		libbson2.so:devel/libbson \
		libcapnp.so:devel/capnproto \
		libgrpc.so:devel/grpc \
		libhiredis.so:databases/hiredis \
		liblog4cpp.so:devel/log4cpp \
		libmongoc2.so:devel/mongo-c-driver \
		libpcap.so:net/libpcap \
		libprotobuf.so:devel/protobuf \
		libutf8proc.so:textproc/utf8proc \
		libzstd.so:archivers/zstd

USES=		cmake compiler:c++20-lang cpe localbase:ldflags pkgconfig ssl

CPE_VENDOR=	pavel-odintsov

USE_GITHUB=	yes
GH_ACCOUNT=	pavel-odintsov

USE_RC_SUBR=	${PORTNAME}

CMAKE_ON=	ENABLE_NETMAP_SUPPORT LINK_WITH_ABSL
CMAKE_OFF=	SET_ABSOLUTE_INSTALL_PATH

CFLAGS_i386=	-march=i586
CXXFLAGS+=	-D_GNU_SOURCE

WRKSRC_SUBDIR=	src
USERS=		${PORTNAME}
GROUPS=		${PORTNAME}
PORTDOCS=	*
OPTIONS_DEFINE=	DOCS

post-patch:
	@${REINPLACE_CMD} -e 's|/etc/networks|${PREFIX}/etc/networks|g' \
		-e 's|/var/run|/var/run/${PORTNAME}|g' ${WRKSRC}/fastnetmon.conf
	@${REINPLACE_CMD} -e 's|/etc/|${PREFIX}/etc/|g' ${WRKSRC}/man/fastnetmon.8

post-install:
	${INSTALL_DATA} ${WRKSRC}/fastnetmon.conf ${STAGEDIR}${PREFIX}/etc/fastnetmon.conf.sample
	${INSTALL_DATA} ${WRKSRC}/networks_list ${STAGEDIR}${PREFIX}/etc/networks_list.sample
	${INSTALL_DATA} ${WRKSRC}/networks_whitelist ${STAGEDIR}${PREFIX}/etc/networks_whitelist.sample
	${MKDIR} ${STAGEDIR}/var/run/fastnetmon ${STAGEDIR}/var/log/fastnetmon ${STAGEDIR}/var/log/fastnetmon_attacks
	${INSTALL_SCRIPT} ${WRKSRC}/notify_about_attack.sh ${STAGEDIR}${PREFIX}/bin/notify_about_attack.sh.sample

post-install-DOCS-on:
	cd ${WRKSRC}/../ && ${COPYTREE_SHARE} "README.md docs" ${STAGEDIR}${DOCSDIR}

.include <bsd.port.options.mk>

.if ${ARCH} == i386
EXTRA_PATCHES+=	${FILESDIR}/i386-patches
.endif

.include <bsd.port.mk>
