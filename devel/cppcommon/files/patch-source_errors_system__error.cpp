--- source/errors/system_error.cpp.orig	2026-02-27 14:10:30 UTC
+++ source/errors/system_error.cpp
@@ -48,7 +48,7 @@ std::string SystemError::Description(int error)
     const int capacity = 1024;
 #if defined(unix) || defined(__unix) || defined(__unix__) || defined(__APPLE__)
     char buffer[capacity];
-#if defined(__APPLE__) || defined(__CYGWIN__)
+#if defined(__APPLE__) || defined(__CYGWIN__) || defined(__FreeBSD__)
     int result = strerror_r(error, buffer, capacity);
     if (result != 0)
 #else
