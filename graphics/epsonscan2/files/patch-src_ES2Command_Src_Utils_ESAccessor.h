--- src/ES2Command/Src/Utils/ESAccessor.h.orig	2026-11-13 08:55:15 UTC
+++ src/ES2Command/Src/Utils/ESAccessor.h
@@ -187,7 +187,7 @@ class CESAccessor{ (protected)
 		{
 		}
 		CSetterFunc(const CSetterFunc& rhs)
-			: m_func(rhs.func)
+			: m_func(rhs.m_func)
 		{
 		}
 		virtual ISetterFunc* Clone()
