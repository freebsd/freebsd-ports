PORTNAME=	nvmupdate
DISTVERSION=	5.00.1.4009.0
CATEGORIES=	sysutils
MASTER_SITES=	https://download.lenovo.com/servers/mig/2026/07/08/64977/:lenovo \
		https://downloadmirror.intel.com/930913/:intel
PKGNAMEPREFIX=	intel-
PKGNAMESUFFIX=	-e810-lenovo
DISTFILES=	${LENOVO_DISTFILE}:lenovo \
		${INTEL_DISTFILE}:intel
EXTRACT_ONLY=	${INTEL_DISTFILE}

MAINTAINER=	kbowling@FreeBSD.org
COMMENT=	NVM update utility for Lenovo Intel E810 adapters
WWW=		https://download.lenovo.com/servers/mig/2026/07/08/64977/intc-lnvgy_fw_nic_net.e800-5.00-1.4009.0-ja9l9-02a2_anyos_comp.html

LICENSE=	IFL IPL
LICENSE_COMB=	multi

LICENSE_NAME_IFL=	Intel Firmware License
LICENSE_NAME_IPL=	Intel Proprietary License
LICENSE_FILE_IFL=	${INTEL_WRKSRC}/Intel_firmware_license.txt
LICENSE_FILE_IPL=	${INTEL_WRKSRC}/license.txt
LICENSE_PERMS_IFL=	dist-mirror dist-sell pkg-mirror pkg-sell auto-accept
LICENSE_PERMS_IPL=	dist-mirror dist-sell pkg-mirror pkg-sell auto-accept

IGNORE_DragonFly=	FreeBSD binary port
ONLY_FOR_ARCHS=	amd64
ONLY_FOR_ARCHS_REASON=	not supported on anything other than amd64

NO_ARCH=	yes
NO_ARCH_IGNORE=	nvmupdate64e
NO_BUILD=	yes
SUB_FILES=	nvmupdate-e810-lenovo
SUB_LIST=	NVMUPDATE_DIR=${NVMUPDATE_DIR}

WRKSRC=		${WRKDIR}

LENOVO_DISTFILE=	${LENOVO_METADATA_PREFIX}-${LENOVO_METADATA_SUFFIX}.zip
INTEL_DISTFILE=		E810_NVMUpdatePackage_v5_10_FreeBSD.tar.gz

INTEL_WRKSRC=		${WRKDIR}/E810/FreeBSDx64
LENOVO_WRKSRC=		${WRKDIR}/lenovo
LENOVO_NVM_WRKSRC=	${WRKDIR}/lenovo-nvm
NVMUPDATE_DIR=		intel-nvmupdate-e810-lenovo

INTEL_FILES=		Intel_Proprietary_License.pdf \
			Intel_firmware_license.txt file_license.txt license.pdf \
			license.txt
LENOVO_METADATA_PREFIX=	intc-lnvgy_fw_nic_net.e800
LENOVO_METADATA_SUFFIX=	5.00-1.4009.0-ja9l9-02a2_anyos_comp
LENOVO_PAYLOAD_SUFFIX=	5.00-1.4009.0-ja9l9-02a_anyos_comp

post-extract:
	${MKDIR} ${LENOVO_WRKSRC} ${LENOVO_NVM_WRKSRC}
	${TAR} -xf ${DISTDIR}/${LENOVO_DISTFILE} -C ${LENOVO_WRKSRC}
.for n in 001 002 003 004
	${TAR} -xf ${LENOVO_WRKSRC}/payloads/${LENOVO_METADATA_PREFIX}.fam${n}-${LENOVO_PAYLOAD_SUFFIX}.uxz \
		-C ${LENOVO_NVM_WRKSRC}
.endfor

do-install:
	${MKDIR} ${STAGEDIR}${PREFIX}/${NVMUPDATE_DIR}
.for f in ${INTEL_FILES}
	${INSTALL_DATA} ${INTEL_WRKSRC}/${f} \
		${STAGEDIR}${PREFIX}/${NVMUPDATE_DIR}/
.endfor
	${INSTALL_DATA} ${FILESDIR}/README.FreeBSD ${FILESDIR}/nvmupdate.cfg \
		${FILESDIR}/source_manifest.txt \
		${STAGEDIR}${PREFIX}/${NVMUPDATE_DIR}/
	${INSTALL_DATA} ${LENOVO_WRKSRC}/${LENOVO_METADATA_PREFIX}-${LENOVO_METADATA_SUFFIX}.txt \
		${STAGEDIR}${PREFIX}/${NVMUPDATE_DIR}/LenovoReadme.txt
	${INSTALL_DATA} ${LENOVO_WRKSRC}/${LENOVO_METADATA_PREFIX}-${LENOVO_METADATA_SUFFIX}.chg \
		${STAGEDIR}${PREFIX}/${NVMUPDATE_DIR}/LenovoChg.chg
.for n in 001 002 003 004
	${INSTALL_DATA} ${LENOVO_WRKSRC}/${LENOVO_METADATA_PREFIX}.fam${n}-${LENOVO_METADATA_SUFFIX}_inventory.json \
		${STAGEDIR}${PREFIX}/${NVMUPDATE_DIR}/inventory-fam${n}.json
	${INSTALL_DATA} ${LENOVO_WRKSRC}/${LENOVO_METADATA_PREFIX}.fam${n}-${LENOVO_METADATA_SUFFIX}_signature.json \
		${STAGEDIR}${PREFIX}/${NVMUPDATE_DIR}/signature-fam${n}.json
.endfor
	${INSTALL_DATA} ${LENOVO_NVM_WRKSRC}/${LENOVO_METADATA_PREFIX}.fam001-${LENOVO_PAYLOAD_SUFFIX}.pldm \
		${STAGEDIR}${PREFIX}/${NVMUPDATE_DIR}/4002-AF-80021D15.bin
	${INSTALL_DATA} ${LENOVO_NVM_WRKSRC}/${LENOVO_METADATA_PREFIX}.fam002-${LENOVO_PAYLOAD_SUFFIX}.pldm \
		${STAGEDIR}${PREFIX}/${NVMUPDATE_DIR}/4003-80021D17.bin
	${INSTALL_DATA} ${LENOVO_NVM_WRKSRC}/${LENOVO_METADATA_PREFIX}.fam003-${LENOVO_PAYLOAD_SUFFIX}.pldm \
		${STAGEDIR}${PREFIX}/${NVMUPDATE_DIR}/4010-80021D19.bin
	${INSTALL_DATA} ${LENOVO_NVM_WRKSRC}/${LENOVO_METADATA_PREFIX}.fam004-${LENOVO_PAYLOAD_SUFFIX}.pldm \
		${STAGEDIR}${PREFIX}/${NVMUPDATE_DIR}/4013-80021D16.bin
	${INSTALL_PROGRAM} ${INTEL_WRKSRC}/nvmupdate64e \
		${STAGEDIR}${PREFIX}/${NVMUPDATE_DIR}/
	${INSTALL_SCRIPT} ${WRKDIR}/nvmupdate-e810-lenovo \
		${STAGEDIR}${PREFIX}/sbin/

.include <bsd.port.mk>
