--- src/config/validation.rs.orig	2026-11-16 16:17:38 UTC
+++ src/config/validation.rs
@@ -1,9 +1,16 @@
-use std::{collections::HashMap, path::PathBuf};
+use std::collections::HashMap;
+#[cfg(not(target_os = "freebsd"))]
+use std::path::PathBuf;
 
+#[cfg(not(target_os = "freebsd"))]
 use futures_util::{FutureExt, StreamExt, TryFutureExt, TryStreamExt, stream};
+#[cfg(not(target_os = "freebsd"))]
 use heim::{disk::Partition, units::information::byte};
+#[cfg(not(target_os = "freebsd"))]
 use indexmap::IndexMap;
-use vector_lib::{buffers::config::DiskUsage, internal_event::DEFAULT_OUTPUT};
+use vector_lib::internal_event::DEFAULT_OUTPUT;
+#[cfg(not(target_os = "freebsd"))]
+use vector_lib::buffers::config::DiskUsage;
 
 use super::{
     ComponentKey, Config, OutputId, Resource, builder::ConfigBuilder, enrichment_table_sinks,
@@ -259,6 +266,13 @@ pub(super) fn check_outputs(config: &ConfigBuilder) ->
     }
 }
 
+#[cfg(target_os = "freebsd")]
+pub(super) async fn check_buffer_preconditions(_config: &Config) -> Result<(), Vec<String>> {
+    // heim 不支援 FreeBSD，無法查詢掛載點容量，略過 disk buffer 的容量檢查。
+    Ok(())
+}
+
+#[cfg(not(target_os = "freebsd"))]
 pub(super) async fn check_buffer_preconditions(config: &Config) -> Result<(), Vec<String>> {
     // We need to assert that Vector's data directory is located on a mountpoint that has enough
     // capacity to allow all sinks with disk buffers configured to be able to use up to their
@@ -378,6 +392,7 @@ Reduce the `max_size` of the buffers to fit within the
     }
 }
 
+#[cfg(not(target_os = "freebsd"))]
 async fn process_partitions(partitions: Vec<Partition>) -> heim::Result<IndexMap<PathBuf, u64>> {
     stream::iter(partitions)
         .map(Ok)
