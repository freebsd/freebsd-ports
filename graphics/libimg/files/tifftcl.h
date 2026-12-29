/* Use the system libtiff directly, not through the bundled Tcl-stubs */
#include <tcl.h>
#include <tiffio.h>
#define Tifftcl_InitStubs(interp, version, exact)	(1)
