--- public/legacy/data/SugarBean.php.orig	2026-12-18 13:55:34 UTC
+++ public/legacy/data/SugarBean.php
@@ -4232,7 +4232,7 @@ class SugarBean
                             }
                         }
                     } else {
-                        $tableAliases[$params['join_table_alias']] = $data['table'];
+                        $tableAliases[$params['join_table_alias']] = ($data['table'] ?? '');
                         $where = preg_replace(
                             '/(^|[\s(])' . $data['name'] . '/',
                             '${1}' . $params['join_table_alias'] . '.' . $data['rname'],
