--- config/rules/defaults.mak	2022-04-06 12:33:45 UTC
+++ config/rules/defaults.mak
@@ -143,6 +143,10 @@ endif
     MATH_LIBRARY= -lm
 endif
 
+# LIBS (even if empty) in the environment would cause the value computed
+# here -- with the top-level directory's paths -- to be exported to all
+# sub-makes, which would then fail to find their project's libraries.
+unexport LIBS
 ifndef LIBS
     LIBS = $(CONFIG_LIBS) $(LOCAL_LIBS) $(PROJECT_LIBS) $(REQUIRED_LIBS) $(MODULE_LIBS) $(MODULE_EXTRA_LIBS) $(DEBUG_LIBS) $(OS_LIBS) $(MATH_LIBRARY) $(COMPILERLIBS) 
 endif
