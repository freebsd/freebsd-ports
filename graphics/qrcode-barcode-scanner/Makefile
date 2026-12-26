PORTNAME=	qrcode-barcode-scanner
DISTVERSION=	0.15.0
CATEGORIES=	graphics
MASTER_SITES=	https://github.com/qrcode-ai-com/qrcode-barcode-scanner-rust/releases/download/v${DISTVERSION}/
DISTNAME=	qrcode-barcode-scanner-cli-${DISTVERSION}-source
DISTFILES=	${DISTNAME}${EXTRACT_SUFX}

MAINTAINER=	contact@qrcode-ai.com
COMMENT=	Read QR codes, Data Matrix and barcodes from images (qrscan)
WWW=		https://qrcode-ai.com/en-US/qr-code-scanner/cli

LICENSE=	APACHE20 ISCL MIT
LICENSE_COMB=	multi
LICENSE_FILE_APACHE20=	${WRKSRC}/crates/qrcode-ai-scanner/LICENSE-APACHE-2.0
LICENSE_FILE_MIT=	${WRKSRC}/LICENSE

USES=		cargo

# The archive holds the whole workspace and its Cargo.lock; only the qrscan crate is built and
# tested. The workspace release profile stays as it is: it checks integer overflow in the rxing
# reader, and the engine catches reader panics, so panic=abort must never be added.
CARGO_BUILD_ARGS=	--package qrcode-barcode-scanner-cli
CARGO_TEST_ARGS=	--package qrcode-barcode-scanner-cli
CARGO_INSTALL_PATH=	crates/qrcode-ai-scanner-cli

PLIST_FILES=	bin/qrscan
PORTDATA=	LICENSING.md NOTICE THIRD-PARTY.md

# The GS1 notice and the third-party notices travel with the program.
post-install:
	@${MKDIR} ${STAGEDIR}${DATADIR}
	${INSTALL_DATA} ${WRKSRC}/LICENSING.md ${WRKSRC}/crates/qrcode-ai-gs1/NOTICE \
		${WRKSRC}/crates/qrcode-ai-scanner/THIRD-PARTY.md ${STAGEDIR}${DATADIR}

# The mixed fixture holds a QR code and a Code 128: every profile must read both.
post-test:
.for profile in fast frame full
	${CARGO_TARGET_DIR}/release/qrscan --profile ${profile} --budget-ms 0 \
		${WRKSRC}/fixtures/symbology/mixed-code128-qr.png > ${WRKDIR}/scan-${profile}.json
	${GREP} -qF '"text": "https://qrc-ai.com/76xMa"' ${WRKDIR}/scan-${profile}.json
	${GREP} -qF '"text": "STOCK-4827"' ${WRKDIR}/scan-${profile}.json
.endfor

.include "Makefile.crates"
.include <bsd.port.mk>
