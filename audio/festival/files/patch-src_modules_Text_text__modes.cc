--- src/modules/Text/text_modes.cc	2026-10-12 23:20:50 UTC
+++ src/modules/Text/text_modes.cc
@@ -49,6 +49,7 @@
 #include <cstdio>
 #include "EST_unix.h"
 #include "festival.h"
+#include <sys/wait.h>
 #include "text.h"
 #include "lexicon.h"
 
@@ -153,10 +154,22 @@ void um_apply_filter(const EST_String &filtername,
     else
     {
 	command = filtername + " '" + infile + "' > " + outfile;
-	if (system(command) != 0)
+	int status = system(command);
+	if (status != 0)
 	{
-	    cerr << "TTS user mode: \"" << outfile << "\" cannot be written to"
-		<< endl;
+	    // Name the failing filter (such as nsgmls for soleml mode),
+	    // rather than blaming the output file
+	    EST_String program = filtername.before(" ");
+	    if (program == "")
+		program = filtername;
+	    if (WIFEXITED(status) && WEXITSTATUS(status) == 127)
+		cerr << "TTS user mode: filter program \"" << program <<
+		    "\" not found -- is it installed and in PATH?" << endl;
+	    else
+		cerr << "TTS user mode: filter \"" << program <<
+		    "\" failed (exit status " <<
+		    (WIFEXITED(status) ? WEXITSTATUS(status) : status) <<
+		    "): " << command << endl;
 	    festival_error();
 	}
     }
