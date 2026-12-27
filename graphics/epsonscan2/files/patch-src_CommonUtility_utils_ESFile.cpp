--- src/CommonUtility/utils/ESFile.cpp.orig	2026-11-13 08:55:15 UTC
+++ src/CommonUtility/utils/ESFile.cpp
@@ -54,6 +54,10 @@ CESFile* CESFile::CreateTempFileInstanceWithPrefix( ES
 //=========================================================================
 CESFile* CESFile::CreateTempFileInstanceWithPrefix( ESString strFolder, ESString strPrefix, ES_OPEN_MODE eOpenMode /*= ES_OPEN_MODE_WRITE_PLUS*/){
 
+ if (!ES_CMN_FUNCS::PATH::ES_IsWritableFolder(strFolder)) {
+  return FALSE;
+ }
+
 	try {
 		CESFile* pcFile = new CESFile();
 		if( !pcFile->CreateTempFile(strFolder, strPrefix, eOpenMode) ){
