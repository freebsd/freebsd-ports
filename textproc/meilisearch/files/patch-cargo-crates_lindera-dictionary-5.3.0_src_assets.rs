--- cargo-crates/lindera-dictionary-5.3.0/src/assets.rs.orig	2006-07-24 01:21:28 UTC
+++ cargo-crates/lindera-dictionary-5.3.0/src/assets.rs
@@ -516,7 +516,7 @@ pub fn fetch(params: FetchParams, builder: DictionaryB
         create_dummy_dictionary_source(&input_dir, params.src_subdir, params.dummy_input)?;
     } else {
         // Source file path for build package
-        let source_path_for_build = &build_dir.join(params.file_name);
+        let source_path_for_build = Path::new("%%DISTDIR%%").join(params.file_name);
 
         // Check if source file already exists and is valid
         let need_download = if source_path_for_build.exists() {
@@ -526,7 +526,7 @@ pub fn fetch(params: FetchParams, builder: DictionaryB
             );
 
             // Verify MD5 hash
-            let mut file = File::open(source_path_for_build).map_err(|err| {
+            let mut file = File::open(&source_path_for_build).map_err(|err| {
                 LinderaErrorKind::Io
                     .with_error(anyhow::anyhow!(err))
                     .add_context(format!(
@@ -559,7 +559,7 @@ pub fn fetch(params: FetchParams, builder: DictionaryB
                     params.md5_hash, actual_md5
                 );
                 // Remove invalid file
-                fs::remove_file(source_path_for_build).map_err(|err| {
+                fs::remove_file(&source_path_for_build).map_err(|err| {
                     LinderaErrorKind::Io
                         .with_error(anyhow::anyhow!(err))
                         .add_context(format!(
@@ -574,66 +574,7 @@ pub fn fetch(params: FetchParams, builder: DictionaryB
         };
 
         if need_download {
-            // Download source file to build directory
-            let tmp_download_path =
-                Path::new(&build_dir).join(params.file_name.to_owned() + ".download");
-
-            // Download a tarball. `http_status_as_error` is turned off so that a
-            // non-2xx response is reported per URL and the next mirror is tried,
-            // rather than aborting the round.
-            let agent: Agent = Agent::config_builder()
-                .user_agent(format!("Lindera/{}", env!("CARGO_PKG_VERSION")))
-                .http_status_as_error(false)
-                .build()
-                .into();
-
-            debug!("Downloading {:?}", params.download_urls);
-            let mut dest = File::create(tmp_download_path.as_path()).map_err(|err| {
-                LinderaErrorKind::Io
-                    .with_error(anyhow::anyhow!(err))
-                    .add_context(format!(
-                        "Failed to create temporary download file: {tmp_download_path:?}"
-                    ))
-            })?;
-            let content = download_with_retry(
-                &agent,
-                params.download_urls.to_vec(),
-                MAX_ROUND,
-                params.md5_hash,
-            )
-            .map_err(|err| {
-                LinderaErrorKind::Io
-                    .with_error(anyhow::anyhow!("{err}"))
-                    .add_context("Failed to download dictionary assets")
-            })?;
-
-            io::copy(&mut Cursor::new(content.as_slice()), &mut dest).map_err(|err| {
-                LinderaErrorKind::Io
-                    .with_error(anyhow::anyhow!(err))
-                    .add_context(format!(
-                        "Failed to copy downloaded content to file: {tmp_download_path:?}"
-                    ))
-            })?;
-            dest.flush().map_err(|err| {
-                LinderaErrorKind::Io
-                    .with_error(anyhow::anyhow!(err))
-                    .add_context(format!(
-                        "Failed to flush download file: {tmp_download_path:?}"
-                    ))
-            })?;
-            drop(dest);
-
-            debug!("Content-Length: {}", content.len());
-            debug!("Downloaded to {}", tmp_download_path.display());
-            rename(tmp_download_path.clone(), source_path_for_build).map_err(|err| {
-                LinderaErrorKind::Io
-                    .with_error(anyhow::anyhow!(err))
-                    .add_context(format!(
-                        "Failed to rename temporary download file: {tmp_download_path:?} to {source_path_for_build:?}"
-                    ))
-            })?;
-
-            info!("Source file cached at: {}", source_path_for_build.display());
+            panic!("No downloading allowed.");
         }
 
         // Decompress a tar.gz file
@@ -649,7 +590,7 @@ pub fn fetch(params: FetchParams, builder: DictionaryB
                 ))
         })?;
 
-        let mut tar_gz = File::open(source_path_for_build).map_err(|err| {
+        let mut tar_gz = File::open(&source_path_for_build).map_err(|err| {
             LinderaErrorKind::Io
                 .with_error(anyhow::anyhow!(err))
                 .add_context(format!(
