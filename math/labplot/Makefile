PORTNAME=	labplot
DISTVERSION=	3.0.0
PORTREVISION=	1
CATEGORIES=	math kde
MASTER_SITES=	KDE/stable/${PORTNAME}/
DIST_SUBDIR=	KDE/${PORTNAME}

MAINTAINER=	kde@FreeBSD.org
COMMENT=	Data plotting and function analysis tool by KDE
WWW=		https://labplot.kde.org/

LICENSE=	GPLv2+
LICENSE_FILE=	${WRKSRC}/LICENSES/GPL-2.0-or-later.txt

LIB_DEPENDS=	libQXlsxQt6.so:devel/qxlsx@qt6 \
		libgsl.so:math/gsl \
		liblz4.so:archivers/liblz4 \
		libmarkdown.so:textproc/discount \
		libpoppler.so:graphics/poppler \
		libpoppler-qt6.so:graphics/poppler-qt6 \
		libzstd.so:archivers/zstd

USES=		bison cmake compiler:c++17-lang desktop-file-utils eigen:3 \
		gettext-tools kde:6 pkgconfig qt:6 shared-mime-info tar:xz xorg
USE_KDE=	archive colorscheme completion config configwidgets coreaddons \
		crash i18n iconthemes kio texteditor parts purpose \
		syntaxhighlighting texteditor textwidgets userfeedback \
		widgetsaddons xmlgui \
		doctools:build ecm:build
USE_QT=		base mqtt serialport svg
USE_XORG=	x11 xcb

CMAKE_OFF=	ENABLE_PYTHON_SDK
CXXFLAGS+=	-Wno-error=undef

PLIST_SUB=	SHLIB_VER=${PORTVERSION}

OPTIONS_DEFINE=		CANTOR FITS FFTW3 HDF5 LIBCERF MATLAB NETCDF ORCUS \
			ORIGINLAB PARQUET PYTHON READSTAT
OPTIONS_DEFAULT:=	${OPTIONS_DEFINE}

CANTOR_DESC=		KDE Cantor support
CANTOR_LIB_DEPENDS=	libcantorlibs.so:math/cantor \
			libspectre.so:print/libspectre
CANTOR_CMAKE_BOOL=	ENABLE_CANTOR

FFTW3_DESC=		Speedier FFTs in the numerical and stats lib (NSL)
FFTW3_LIB_DEPENDS=	libfftw3.so:math/fftw3
FFTW3_CMAKE_BOOL=	ENABLE_FFTW

FITS_DESC=		Flexible Image Transport System (FITS) data support
FITS_LIB_DEPENDS=	libcfitsio.so:astro/cfitsio
FITS_CMAKE_BOOL=	ENABLE_FITS

HDF5_DESC=		Reading and writing self-describing array data
HDF5_LIB_DEPENDS=	libhdf5.so:science/hdf5
HDF5_CMAKE_BOOL=	ENABLE_HDF5

LIBCERF_DESC=		Complex error functions support
LIBCERF_LIB_DEPENDS=	libcerf.so:math/libcerf
LIBCERF_CMAKE_BOOL=	ENABLE_LIBCERF

MATLAB_DESC=		MATLAB MAT file support
MATLAB_LIB_DEPENDS=	libmatio.so:math/matio
MATLAB_CMAKE_BOOL=	ENABLE_MATIO

NETCDF_DESC=		Interfaces for array-oriented data access
NETCDF_LIB_DEPENDS=	libnetcdf.so:science/netcdf
NETCDF_CMAKE_BOOL=	ENABLE_NETCDF

ORCUS_DESC=		Spreadsheet processing filters (via liborcus)
ORCUS_LIB_DEPENDS=	libixion-0.20.so:textproc/libixion \
			liborcus-0.21.so:devel/liborcus
ORCUS_CMAKE_BOOL=	ENABLE_ORCUS

ORIGINLAB_DESC=		OriginLab project files support
ORIGINLAB_LIB_DEPENDS=	liborigin.so:math/liborigin
ORIGINLAB_CMAKE_BOOL=	ENABLE_LIBORIGIN

PARQUET_DESC=		Apache Parquet/Arrow IPC/ORC support
PARQUET_LIB_DEPENDS=	libarrow.so:databases/arrow
PARQUET_CMAKE_BOOL=	ENABLE_PARQUET

PYTHON_DESC=		Python scripting support
PYTHON_USES=		python
PYTHON_BUILD_DEPENDS=	shiboken6:devel/shiboken6-tools \
			${PYTHON_PKGNAMEPREFIX}pyside6>0:devel/pyside6@${PY_FLAVOR}
PYTHON_LIB_DEPENDS=	libshiboken6.abi${PYTHON_MAJOR_VER}.so:devel/shiboken6@${PY_FLAVOR}
PYTHON_RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}pyside6>0:devel/pyside6@${PY_FLAVOR}
PYTHON_CMAKE_BOOL=	ENABLE_PYTHON_SCRIPTING

READSTAT_DESC=		SAS, SPSS, Stata data support
READSTAT_LIB_DEPENDS=	libreadstat.so:math/readstat
READSTAT_USES=		iconv
READSTAT_CMAKE_BOOL=	ENABLE_READSTAT

.include <bsd.port.mk>
