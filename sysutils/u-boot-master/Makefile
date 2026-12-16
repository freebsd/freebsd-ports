#
# Common infrastructure for u-boot ports
#

PORTNAME=	u-boot
PORTVERSION=	${UBOOT_VERSION}
CATEGORIES=	sysutils
PKGNAMESUFFIX?=	-${MODEL}
DIST_SUBDIR=	u-boot

MAINTAINER?=	uboot@FreeBSD.org
COMMENT=	Cross-build das u-boot for model ${MODEL}
WWW?=		https://www.denx.de/wiki/U-Boot

LICENSE=	GPLv2

BUILD_DEPENDS+=	bash:shells/bash \
		gsed:textproc/gsed \
		gdate:sysutils/coreutils \
		swig:devel/swig \
		dtc>=1.4.1:sysutils/dtc \
		mkimage:sysutils/u-boot-tools \
		${PYTHON_PKGNAMEPREFIX}setuptools-pkg>=0:devel/py-setuptools-pkg@${PY_FLAVOR}
BUILD_DEPENDS+=	${COMPILER}:devel/${COMPILER}

# For mkeficapsule
BUILD_DEPENDS+=	gnutls>=0:security/gnutls
LIB_DEPENDS+=	libuuid.so:misc/libuuid

USES=		bison compiler:c11 gmake python:build perl5 pkgconfig shebangfix ssl
USE_PERL5=	build
BINARY_ALIAS=	bison=${LOCALBASE}/bin/bison \
		date=${LOCALBASE}/bin/gdate \
		dtc=${LOCALBASE}/bin/dtc \
		python3=${PYTHON_CMD} \
		sed=${LOCALBASE}/bin/gsed \
		touch=${LOCALBASE}/bin/gtouch

SHEBANG_FILES=	tools/binman/binman
SSP_UNSAFE=	yes
UBOOT_DIR=	share/u-boot/${PORTNAME}${PKGNAMESUFFIX}
INST=		${PREFIX}/${UBOOT_DIR}
DESCR?=		${.CURDIR}/pkg-descr

MAKE_ENV+=	CROSS_COMPILE=${CROSS_COMPILE} PYTHON=${PYTHON_CMD}
MAKE_ARGS+=	${ARCHFLAGS} V=1 HOSTCFLAGS="${CFLAGS} -I${OPENSSLINC}" \
		HOSTLDFLAGS="${LDFLAGS} -L${OPENSSLLIB}"

NO_ARCH=	yes

# Use upstreamed patches not yet mainlined
PATCH_DIST_STRIP=	-p1
PATCH_SITES+=	https://patchwork.ozlabs.org/patch/

# Sanity checks
.if !defined(MODEL) && !defined(BOARD_CONFIG) && !defined(FAMILY)
MODEL=		NONE
IGNORE=		is a metaport; there is nothing to build
.else
.if !defined(MODEL)
IGNORE+=	MODEL is not defined
.endif
.if !defined(BOARD_CONFIG)
IGNORE+=	BOARD_CONFIG is not defined
.endif
.if !defined(FAMILY)
IGNORE+=	FAMILY is not defined
.endif
.endif

# Overrides for OMAP family
UBOOT_PLIST_OMAP=u-boot.img MLO
UBOOT_METADATA_OMAP_FILES=	${UBOOT_PLIST_OMAP}
UBOOT_METADATA_OMAP_METHOD=	file

# Overrides for ALLWINNER family
UBOOT_PLIST_ALLWINNER=u-boot-sunxi-with-spl.bin
UBOOT_METADATA_ALLWINNER_FILES=		${UBOOT_PLIST_ALLWINNER}
UBOOT_METADATA_ALLWINNER_METHOD=	raw
UBOOT_METADATA_ALLWINNER_RAW_OFFSET=	8
UBOOT_METADATA_ALLWINNER_RAW_BS=	1k

# Overrides for ALLWINNER64 family
UBOOT_PLIST_ALLWINNER64=${UBOOT_PLIST_ALLWINNER}
UBOOT_ARCH_ALLWINNER64=aarch64
UBOOT_METADATA_ALLWINNER64_FILES=	${UBOOT_PLIST_ALLWINNER64}
UBOOT_METADATA_ALLWINNER64_METHOD=	raw
UBOOT_METADATA_ALLWINNER64_RAW_OFFSET=	1
UBOOT_METADATA_ALLWINNER64_RAW_BS=	128k

# Overrides for Zynq 7000 family
UBOOT_PLIST_ZYNQ_7000=u-boot.img boot.bin uEnv.txt
UBOOT_MOVE_ZYNQ_7000=${WRKSRC}/spl/boot.bin ${.CURDIR}/files/uEnv.txt

# Overrides for RPI family
UBOOT_PLIST_RPI=	u-boot.bin
UBOOT_METADATA_RPI_FILES=	${UBOOT_PLIST_RPI}
UBOOT_METADATA_RPI_METHOD=	file

# Overrides for IMX6 family
UBOOT_METADATA_IMX6_FILES=	u-boot.imx
UBOOT_METADATA_IMX6_METHOD=	raw
UBOOT_METADATA_IMX6_RAW_OFFSET=	2
UBOOT_METADATA_IMX6_RAW_BS=	512

# Override for RK3328 family
UBOOT_PLIST_RK3328=	idbloader.img u-boot.itb
UBOOT_ARCH_RK3328=	aarch64

# Override for RK3399 family
UBOOT_PLIST_RK3399=	idbloader.img u-boot.itb
UBOOT_ARCH_RK3399=	aarch64

# Override for RK356X family
UBOOT_PLIST_RK356X=	idbloader.img u-boot.itb
UBOOT_ARCH_RK356X=	aarch64

# Override for RK3588 family
UBOOT_PLIST_RK3588=	idbloader.img u-boot.itb
UBOOT_ARCH_RK3588=	aarch64

# Override for ARMADA38X family
UBOOT_PLIST_ARMADA38X=	u-boot-with-spl.kwb
UBOOT_METADATA_ARMADA38X_FILES=		${UBOOT_PLIST_ARMADA38X}
UBOOT_METADATA_ARMADA38X_METHOD=	raw
UBOOT_METADATA_ARMADA38X_RAW_OFFSET=	1
UBOOT_METADATA_ARMADA38X_RAW_BS=	512

# Override for QEMU family
UBOOT_PLIST_QEMU=	u-boot.bin

# Override for MT7986 family
UBOOT_PLIST_MT7986=	bl2.img u-boot.fip
UBOOT_ARCH_MT7986=	aarch64
UBOOT_MOVE_MT7986=	${MT7986_ATF}/bl2.img

# Uboot variables
.if !defined(UBOOT_VERSION) && defined(UBOOT_VERSION_${FAMILY:tu})
UBOOT_VERSION=${UBOOT_VERSION_${FAMILY:tu}}
.endif
UBOOT_VERSION?=	2026.10

# Releases up to 2026.07 are tarballs on ftp.denx.de.  The project does not
# publish tarballs there anymore, fetch the tags of newer releases from its
# GitLab instance.  Slave ports can still pin an older version.
.if ${UBOOT_VERSION:C/[^0-9]//g} >= 202610
USE_GITLAB=	yes
GL_SITE=	https://git.u-boot-project.org
GL_ACCOUNT=	u-boot
GL_PROJECT=	u-boot
GL_TAGNAME=	v${UBOOT_VERSION}
.else
MASTER_SITES=	https://ftp.denx.de/pub/u-boot/ \
		ftp://ftp.denx.de/pub/u-boot/
USES+=		tar:bz2
.endif

# If a slave port defines a PORTREVISION use it
.if defined(U_BOOT_SLAVE_PORTREVISION_${UBOOT_VERSION})
PORTREVISION=	${U_BOOT_SLAVE_PORTREVISION_${UBOOT_VERSION}}
.endif

.if !defined(UBOOT_PLIST) && defined(UBOOT_PLIST_${FAMILY:tu})
UBOOT_PLIST=${UBOOT_PLIST_${FAMILY:tu}}
.endif
UBOOT_PLIST?=u-boot.img

.if !defined(UBOOT_ARCH) && defined(UBOOT_ARCH_${FAMILY:tu})
UBOOT_ARCH=${UBOOT_ARCH_${FAMILY:tu}}
.endif
UBOOT_ARCH?=	arm

.if ${UBOOT_ARCH} == arm
CROSS_COMPILE=arm-none-eabi-
ARCHFLAGS=ARCH=${UBOOT_ARCH}
.elif ${UBOOT_ARCH} == aarch64
CROSS_COMPILE=aarch64-none-elf-
ARCHFLAGS=ARCH=arm
.if ${FAMILY} == allwinner64
MAKE_ENV+=	SCP=/dev/null
.endif
.elif ${UBOOT_ARCH} == riscv64
CROSS_COMPILE=riscv64-none-elf-
ARCHFLAGS=ARCH=riscv
.else
# Best guess for other architectures
CROSS_COMPILE=${UBOOT_ARCH}-none-elf-
ARCHFLAGS=ARCH=${UBOOT_ARCH}
.endif
COMPILER?=${CROSS_COMPILE}gcc

.if !defined(UBOOT_MOVE) && defined(UBOOT_MOVE_${FAMILY:tu})
UBOOT_MOVE=${UBOOT_MOVE_${FAMILY:tu}}
.endif

# Per family dependancies
.if defined(FAMILY) && ${FAMILY} == allwinner64
.if defined(SUBFAMILY) && ${SUBFAMILY} == h6
BUILD_DEPENDS+=	${LOCALBASE}/share/atf-sun50i_h6/bl31.bin:sysutils/atf-sun50i_h6
MAKE_ENV+=	BL31=${LOCALBASE}/share/atf-sun50i_h6/bl31.bin
.else
BUILD_DEPENDS+=	${LOCALBASE}/share/atf-sun50i_a64/bl31.bin:sysutils/atf-sun50i_a64
MAKE_ENV+=	BL31=${LOCALBASE}/share/atf-sun50i_a64/bl31.bin
.endif
.endif

.if defined(FAMILY) && ${FAMILY} == rk3328
BUILD_DEPENDS+=	${LOCALBASE}/share/atf-rk3328/bl31.elf:sysutils/atf-rk3328 \
		${PYTHON_PKGNAMEPREFIX}pyelftools>0:devel/py-pyelftools@${PY_FLAVOR}
MAKE_ENV+=	BL31=${LOCALBASE}/share/atf-rk3328/bl31.elf
.endif

.if defined(FAMILY) && ${FAMILY} == rk3399
BUILD_DEPENDS+=	${LOCALBASE}/share/atf-rk3399/bl31.elf:sysutils/atf-rk3399 \
		${PYTHON_PKGNAMEPREFIX}pyelftools>0:devel/py-pyelftools@${PY_FLAVOR}
MAKE_ENV+=	BL31=${LOCALBASE}/share/atf-rk3399/bl31.elf
.endif

.if defined(FAMILY) && ${FAMILY} == rk356X
BUILD_DEPENDS+=	${LOCALBASE}/share/rkbin/rk35/rk3566_ddr_1056MHz_v1.26.bin:sysutils/rkbin \
		${PYTHON_PKGNAMEPREFIX}pyelftools>0:devel/py-pyelftools@${PY_FLAVOR}
MAKE_ENV+=	BL31=${LOCALBASE}/share/rkbin/rk35/rk3568_bl31_v1.46.elf \
		ROCKCHIP_TPL=${LOCALBASE}/share/rkbin/rk35/rk3566_ddr_1056MHz_v1.26.bin
.endif

.if defined(FAMILY) && ${FAMILY} == rk3588
BUILD_DEPENDS+=	${LOCALBASE}/share/rkbin/rk35/rk3588_ddr_lp4_2112MHz_lp5_2400MHz_v1.24.bin:sysutils/rkbin \
		${PYTHON_PKGNAMEPREFIX}pyelftools>0:devel/py-pyelftools@${PY_FLAVOR}
MAKE_ENV+=	BL31=${LOCALBASE}/share/rkbin/rk35/rk3588_bl31_v1.56.elf \
		ROCKCHIP_TPL=${LOCALBASE}/share/rkbin/rk35/rk3588_ddr_lp4_2112MHz_lp5_2400MHz_v1.24.bin
.endif

.if defined(FAMILY) && ${FAMILY} == mt7986
MT7986_BOOT_DEVICE?=	sdmmc
MT7986_ATF=	${LOCALBASE}/share/atf-mt7986/${MT7986_BOOT_DEVICE}-ddr4
BUILD_DEPENDS+=	${MT7986_ATF}/bl31.bin:sysutils/atf-mt7986 \
		fiptool:sysutils/fiptool
.endif

# Each u-boot family has different files to include, bring them in.
.for i in ${UBOOT_PLIST}
PLIST_FILES+=	${UBOOT_DIR}/${i}
.endfor
PLIST_FILES+=	${UBOOT_DIR}/README

.if defined(PLIST_EXTRAS)
.for i in ${PLIST_EXTRAS}
PLIST_FILES+=	${UBOOT_DIR}/${i}
.endfor
.endif

.if !defined(NO_METADATA)
.if defined(UBOOT_METADATA_${FAMILY:tu}_METHOD)
METADATA_METHOD=${UBOOT_METADATA_${FAMILY:tu}_METHOD}
METADATA_FILES=${UBOOT_METADATA_${FAMILY:tu}_FILES}
PLIST_FILES+=	${UBOOT_DIR}/metadata
UBOOT_PLIST+=	metadata
.if ${METADATA_METHOD} == "raw"
METADATA_OFFSET=${UBOOT_METADATA_${FAMILY:tu}_RAW_OFFSET}
METADATA_BS=${UBOOT_METADATA_${FAMILY:tu}_RAW_BS}
.elif ${METADATA_METHOD} == "file"
.else
.error "Unsupported METADATA_METHOD"
.endif
.endif
.endif

post-patch:
	@${REINPLACE_CMD} -e "s|make|${MAKE_CMD}|" ${WRKSRC}/scripts/kconfig/merge_config.sh
.if defined(METADATA_METHOD)
	@echo "METHOD=uboot-${METADATA_METHOD}" > ${WRKSRC}/metadata
	@echo "FILES=\"${METADATA_FILES}\"" >> ${WRKSRC}/metadata
.if ${METADATA_METHOD} == "raw"
	@echo "OFFSET=${METADATA_OFFSET}" >> ${WRKSRC}/metadata
	@echo "BS=${METADATA_BS}" >> ${WRKSRC}/metadata
.elif ${METADATA_METHOD} == "file"
.endif
.endif

.if ${UBOOT_ARCH} == arm && !defined(CONFIG_FRAGMENT)
# For armv6/v7 we want do disable secure mode and cache cleaning
# Use a KConfig fragment for that
FRAGMENT_NAME=		FreeBSD_Fragment
CONFIG_FRAGMENT=	${FILESDIR}/${FRAGMENT_NAME}
.endif

.if defined(CONFIG_FRAGMENT)
do-configure:
	${CP} ${CONFIG_FRAGMENT} ${WRKSRC}/configs/
	(cd ${WRKSRC}; ${SETENV} ${CONFIGURE_ENV} ${MAKE_ENV} scripts/kconfig/merge_config.sh configs/${BOARD_CONFIG} configs/${FRAGMENT_NAME})
.else
do-configure:
	(cd ${WRKSRC}; ${SETENV} ${CONFIGURE_ENV} ${MAKE_ENV} ${MAKE_CMD} ${MAKE_ARGS} ${BOARD_CONFIG})
.endif

post-build:
.if defined(UBOOT_EXTRA_TARGETS)
.for i in ${UBOOT_EXTRA_TARGETS}
	(cd ${WRKSRC}; ${SETENV} ${CONFIGURE_ENV} ${MAKE_ENV} ${MAKE_CMD} ${MAKE_ARGS} ${i})
.endfor
.endif
.if defined(FAMILY) && ${FAMILY} == mt7986
	${LOCALBASE}/bin/fiptool create --soc-fw ${MT7986_ATF}/bl31.bin \
		--nt-fw ${WRKSRC}/u-boot.bin ${WRKSRC}/u-boot.fip
.endif
# If we need to put anything into WRKSRC, do so now so we can build the PLIST
# in do-install
.if defined(UBOOT_MOVE)
pre-install:
	${CP} ${UBOOT_MOVE} ${WRKSRC}
.endif

do-install:
	${MKDIR} ${STAGEDIR}/${INST}
.for i in ${UBOOT_PLIST}
	${INSTALL_DATA} ${WRKSRC}/${i} ${STAGEDIR}/${INST}
.endfor
	${INSTALL_DATA} ${DESCR} ${STAGEDIR}/${INST}/README

.if ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-a13-olinuxino || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-a64-olinuxino || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-bananapi || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-bananapi-r2-pro || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-bananapi-r3 || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-bananapi-r3-emmc || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-bananapim2 || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-beaglebone || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-bhyve-arm64 || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-bhyve-riscv || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-chip || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-clearfog || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-cm3588-nas || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-cubieboard || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-cubieboard2 || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-cubox-hummingboard || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-firefly-rk3399 || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-nanopi-a64 || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-nanopi-m1plus || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-nanopi-neo || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-nanopi-neo-air || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-nanopi-neo2 || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-nanopi-r2s || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-nanopi-r4s || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-nanopi-r5s || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-nanopi-r6s || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-olimex-a20-som-evb || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-olinuxino-lime || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-olinuxino-lime2 || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-olinuxino-lime2-emmc || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-orangepi-one || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-orangepi-pc || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-orangepi-pc-plus || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-orangepi-pc2 || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-orangepi-plus-2e || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-orangepi-r1 || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-orangepi-zero || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-orangepi-zero-plus || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-pcduino3 || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-pine-h64 || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-pine64 || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-pine64-lts || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-pinebook || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-pinebookpro || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-pinetab || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-qemu-arm || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-qemu-arm64 || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-qemu-riscv64 || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-quartz64-a || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-quartz64-b || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-radxa-zero3 || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-riotboard || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-rock-pi-4 || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-rock64 || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-rockpro64 || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-rpi || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-rpi-0-w || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-rpi-arm64 || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-rpi2 || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-rpi3 || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-rpi3-32 || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-rpi4 || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-sifive-fu540 || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-sifive-fu740 || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-sinovoip-bpi-m3 || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-sopine || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-sopine-spi || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-starfive-visionfive2 || \
    ${.CURDIR:H:T}/${.CURDIR:T} == sysutils/u-boot-wandboard
USES+=		cpe
CPE_VENDOR=	denx
.endif

.include <bsd.port.mk>
