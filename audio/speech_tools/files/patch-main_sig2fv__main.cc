--- main/sig2fv_main.cc	2022-04-06 12:33:45 UTC
+++ main/sig2fv_main.cc
@@ -189,7 +189,7 @@ int main(int argc, char *argv[])
 	 "-window_type <string> Type of window used on waveform. \n"
 	 "    Permissible types are: \n" +
 	 EST_Window::options_supported() + 
-	 "    default: \"DEFAULT_WINDOW\"\n\n"
+	 "    default: " DEFAULT_WINDOW "\n\n"
 	 "-lpc_order <int>      Order of lpc analysis. \n\n"
 	 "-ref_order <int>      Order of lpc reflection coefficient analysis. \n\n"
 	 "-cep_order <int>      Order of lpc cepstral analysis.\n\n"
