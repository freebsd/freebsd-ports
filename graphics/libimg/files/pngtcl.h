/* Use the system libpng directly, not through the bundled Tcl-stubs */
#include <tcl.h>
#include <png.h>
#define Pngtcl_InitStubs(interp, version, exact)	(1)
