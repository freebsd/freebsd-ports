--- libs/native/src/main/java/org/elasticsearch/nativeaccess/lib/PosixSymbolResolver.java.orig	2026-12-01 21:11:56 UTC
+++ libs/native/src/main/java/org/elasticsearch/nativeaccess/lib/PosixSymbolResolver.java
@@ -23,9 +23,10 @@ public final class PosixSymbolResolver implements Symb
     @Override
     public ResolvedSymbol resolve(String symbolName, SymbolLookup lookup) {
         if ("fstat64".equals(symbolName)) {
-            var fstat64 = lookup.find("fstat64");
+            String fstatFunc = System.getProperty("os.name").equals("FreeBSD") ? "fstat" : "fstat64";
+            var fstat64 = lookup.find(fstatFunc);
             if (fstat64.isPresent()) {
-                return new ResolvedSymbol("fstat64", fstat64.get());
+                return new ResolvedSymbol(fstatFunc, fstat64.get());
             }
             var fxstat = lookup.find("__fxstat").orElseThrow(() -> new UnsatisfiedLinkError("neither fstat64 nor __fxstat found"));
             return new ResolvedSymbol("__fxstat", fxstat);
