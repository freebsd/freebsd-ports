--- src/ES2FileFormat/Header/IO/FKSource.h.orig	2026-11-13 08:55:16 UTC
+++ src/ES2FileFormat/Header/IO/FKSource.h
@@ -45,7 +45,7 @@ class CFKSource : public IFKSource (public)
 	}
 
 
-	ES_CMN_FUNCS::BUFFER::IESBuffer& GetSource( );
+	ES_CMN_FUNCS::BUFFER::IESBuffer& GetSource( ) override;
 
 
 	//---------------------------------------------------------------------------------------
