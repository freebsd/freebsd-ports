--- filesystem.c.orig	2026-11-28 09:56:24 UTC
+++ filesystem.c
@@ -108,7 +108,7 @@ native_read( void *ctx, void *stream, void *buffer, si
 {
   (void)ctx;
   *transferred = fread( buffer, 1, requested, stream );
-  return ferror( stream ) ? IO_ERROR : LIBSPECTRUM_ERROR_NONE;
+  return ferror( (FILE *)stream ) ? IO_ERROR : LIBSPECTRUM_ERROR_NONE;
 }
 
 static libspectrum_error
@@ -117,7 +117,7 @@ native_write( void *ctx, void *stream, const void *buf
 {
   (void)ctx;
   *transferred = fwrite( buffer, 1, requested, stream );
-  return ferror( stream ) ? IO_ERROR : LIBSPECTRUM_ERROR_NONE;
+  return ferror( (FILE *)stream ) ? IO_ERROR : LIBSPECTRUM_ERROR_NONE;
 }
 
 static libspectrum_error
