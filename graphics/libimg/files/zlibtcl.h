/* Use the system zlib directly, not through the bundled Tcl-stubs */
#include <tcl.h>
#include <zlib.h>
#define Zlibtcl_InitStubs(interp, version, exact)	(1)
