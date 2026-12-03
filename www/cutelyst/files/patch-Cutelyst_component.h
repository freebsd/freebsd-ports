Fix build with Qt >= 6.12.0

The Q_FLAGS macro is deprecated since Qt 5.5 and because this project
builds with -Werror enabled, it fails on deprecated macros.

--- Cutelyst/component.h.orig	2024-12-24 00:20:51 UTC
+++ Cutelyst/component.h
@@ -30,7 +30,6 @@ class CUTELYST_EXPORT Component : public QObject
 {
     Q_OBJECT
     Q_DECLARE_PRIVATE(Component)
-    Q_FLAGS(Modifiers)
 public:
     /**  This value defines which kind of modifiers should be executed. */
     enum Modifier {
@@ -40,8 +39,8 @@ class CUTELYST_EXPORT Component : public QObject
         AroundExecute = 3 << 1,
         AfterExecute  = 4 << 1,
     };
-    Q_ENUM(Modifier)
     Q_DECLARE_FLAGS(Modifiers, Modifier)
+    Q_FLAG(Modifiers)
 
     /**
      * This is the base class for many %Cutelyst objects,
