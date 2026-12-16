--- tests/ctf-writer/ctf_writer.c.orig	2026-12-13 17:08:32 UTC
+++ tests/ctf-writer/ctf_writer.c
@@ -19,6 +19,8 @@
  * 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.
  */
 
+#include <sys/param.h>
+#include <sys/wait.h>
 #include <babeltrace2-ctf-writer/writer.h>
 #include <babeltrace2-ctf-writer/clock.h>
 #include <babeltrace2-ctf-writer/clock-class.h>
