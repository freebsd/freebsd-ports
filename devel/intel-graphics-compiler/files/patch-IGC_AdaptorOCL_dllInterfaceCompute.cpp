--- IGC/AdaptorOCL/dllInterfaceCompute.cpp.orig	2026-11-18 00:00:00 UTC
+++ IGC/AdaptorOCL/dllInterfaceCompute.cpp
@@ -492,7 +492,7 @@ bool TranslateSPIRVToLLVM(const STB_TranslateInputArgs
     GenerateSPIRVExtensionsMD(Context, *LLVMModule, SPIRVBinary.str());
 
     if (IGC_IS_FLAG_ENABLED(ShaderDumpTranslationOnly))
-      LLVMModule->dump();
+      LLVMModule->print(llvm::errs(), nullptr);
   }
 
   return success;
