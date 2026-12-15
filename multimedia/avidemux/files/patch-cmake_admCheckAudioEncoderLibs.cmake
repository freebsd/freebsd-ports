--- cmake/admCheckAudioEncoderLibs.cmake.orig	2026-12-15 02:16:21 UTC
+++ cmake/admCheckAudioEncoderLibs.cmake
@@ -163,7 +163,10 @@ IF (FAAC)
 MESSAGE(STATUS "*****************")
 
 IF (FAAC)
-	FIND_HEADER_AND_LIB(FAAC faac.h faac faacEncClose)
+	FIND_HEADER_AND_LIB(FAAC faac.h faac faac_encoder_close)
+	IF (NOT FAAC_FOUND)
+		FIND_HEADER_AND_LIB(FAAC faac.h faac faacEncClose)
+	ENDIF (NOT FAAC_FOUND)
 	PRINT_LIBRARY_INFO("FAAC" FAAC_FOUND "${FAAC_INCLUDE_DIR}" "${FAAC_LIBRARY_DIR}")
 
 	IF (FAAC_FOUND)
