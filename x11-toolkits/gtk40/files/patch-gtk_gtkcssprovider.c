Backport of https://github.com/GNOME/gtk/commit/65986a3de34b30dd20f598fb6bc5c7b43adc62fb
css provider: Handle resources during reload

--- gtk/gtkcssprovider.c.orig
+++ gtk/gtkcssprovider.c
@@ -188,6 +188,7 @@
                                                GtkCssSection    *section,
                                                const GError     *error);
 static void gtk_css_provider_reset            (GtkCssProvider        *css_provider);
+static void gtk_css_provider_unload           (GtkCssProvider        *css_provider);
 
 
 static void gtk_css_provider_load_internal (GtkCssProvider *css_provider,
@@ -914,17 +915,8 @@
 
   if (priv->needs_rerender && priv->source != NULL)
     {
-      GBytes *source = g_bytes_ref (priv->source);
-      GFile *source_file = NULL;
-
-      if (priv->source_file != NULL)
-        source_file = g_object_ref (priv->source_file);
-
-      gtk_css_provider_reset (css_provider);
-      gtk_css_provider_load_internal (css_provider, NULL, source_file, source);
-
-      priv->source = source;
-      priv->source_file = source_file;
+      gtk_css_provider_unload (css_provider);
+      gtk_css_provider_load_internal (css_provider, NULL, priv->source_file, priv->source);
 
       gtk_style_provider_changed (GTK_STYLE_PROVIDER (css_provider));
     }
@@ -990,11 +982,28 @@
 }
 
 static void
-gtk_css_provider_reset (GtkCssProvider *css_provider)
+gtk_css_provider_unload (GtkCssProvider *css_provider)
 {
   GtkCssProviderPrivate *priv = gtk_css_provider_get_instance_private (css_provider);
   guint i;
 
+  g_hash_table_remove_all (priv->symbolic_colors);
+  g_hash_table_remove_all (priv->keyframes);
+
+  for (i = 0; i < priv->rulesets->len; i++)
+    gtk_css_ruleset_clear (&g_array_index (priv->rulesets, GtkCssRuleset, i));
+  g_array_set_size (priv->rulesets, 0);
+  _gtk_css_selector_tree_free (priv->tree);
+  priv->tree = NULL;
+}
+
+static void
+gtk_css_provider_reset (GtkCssProvider *css_provider)
+{
+  GtkCssProviderPrivate *priv = gtk_css_provider_get_instance_private (css_provider);
+
+  gtk_css_provider_unload (css_provider);
+
   g_clear_pointer (&priv->source, g_bytes_unref);
   g_clear_object (&priv->source_file);
 
@@ -1010,15 +1019,6 @@
       g_free (priv->path);
       priv->path = NULL;
     }
-
-  g_hash_table_remove_all (priv->symbolic_colors);
-  g_hash_table_remove_all (priv->keyframes);
-
-  for (i = 0; i < priv->rulesets->len; i++)
-    gtk_css_ruleset_clear (&g_array_index (priv->rulesets, GtkCssRuleset, i));
-  g_array_set_size (priv->rulesets, 0);
-  _gtk_css_selector_tree_free (priv->tree);
-  priv->tree = NULL;
 }
 
 static gboolean
