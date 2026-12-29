/* Use the system libjpeg directly, not through the bundled Tcl-stubs */
#include <tcl.h>
#include <stdio.h>
#undef EXTERN	/* both tcl.h and jmorecfg.h define it */
#include <jpeglib.h>
#include <jerror.h>
#define Jpegtcl_InitStubs(interp, version, exact)	(1)
