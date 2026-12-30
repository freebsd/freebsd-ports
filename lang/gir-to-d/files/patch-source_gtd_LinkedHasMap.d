https://github.com/gtkd-developers/gir-to-d/pull/47

--- source/gtd/LinkedHasMap.d.orig	2025-04-14 20:29:27 UTC
+++ source/gtd/LinkedHasMap.d
@@ -222,7 +222,7 @@ struct LinkedHashMap(Key, Value)
 	/**
 	 * Returns: true if this and that are equal.
 	 */
-	bool opEquals(inout typeof(this) that) inout nothrow pure @safe
+	bool opEquals(const typeof(this) that) const nothrow pure @safe
 	{
 		return data == that.data;
 	}
