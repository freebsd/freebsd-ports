--- config/compilers/gcc_defaults.mak	2022-04-06 12:33:45 UTC
+++ config/compilers/gcc_defaults.mak
@@ -96,8 +96,8 @@ COMPILERLIBS= $(COMPILER_LIBS_DIR:%=-L%) $(OMP_OPTS)
 
 ## special ways of doing things, blank means default
 
-MAKE_DEPEND_C = $(CC) -MM $(INCLUDES) $(TEMPLATES) $(TEMPLATE_SPECIFIC)
-MAKE_DEPEND_CXX = $(CXX) -MM $(INCLUDES) $(TEMPLATES) $(TEMPLATE_SPECIFIC)
+MAKE_DEPEND_C = $(CC) -MM $(INCLUDES) $(TEMPLATES) $(TEMPLATE_SPECIFIC) $(USER_CPPFLAGS)
+MAKE_DEPEND_CXX = $(CXX) -MM $(INCLUDES) $(TEMPLATES) $(TEMPLATE_SPECIFIC) $(USER_CPPFLAGS)
 BUILD_LIB   = $(AR) crv
 INDEX_LIB   = $(RANLIB)
 
