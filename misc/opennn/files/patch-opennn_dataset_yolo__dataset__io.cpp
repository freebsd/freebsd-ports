-- fix build on i386:
-- yolo_dataset_io.cpp:1129:10: error: non-constant-expression cannot be narrowed from type 'long long' to 'int' in initializer list [-Wc++11-narrowing]

--- opennn/dataset/yolo_dataset_io.cpp.orig	2026-12-13 10:41:44 UTC
+++ opennn/dataset/yolo_dataset_io.cpp
@@ -1126,9 +1126,9 @@ void YoloDataset::from_JSON(const JsonDocument& docume
 
     set(read_json_string(source, "ImagesPath"),
         read_json_string(source, "LabelsPath"),
-        {read_json_index(source, "Height"),
-         read_json_index(source, "Width"),
-         read_json_index(source, "Channels")},
+        {(int)read_json_index(source, "Height"),
+         (int)read_json_index(source, "Width"),
+         (int)read_json_index(source, "Channels")},
         read_json_index(source, "GridSize"),
         read_json_index(source, "BoxesPerCell"),
         anchors_from_json(source));
