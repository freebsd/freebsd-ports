--- crates/config/src/private_directory.rs.orig	2026-12-30 00:00:00 UTC
+++ crates/config/src/private_directory.rs	2027-01-01 14:00:00 UTC
@@ -2529,7 +2529,29 @@
         Ok(())
     }
 
-    #[cfg(not(any(target_os = "macos", target_os = "linux", target_os = "android")))]
+    #[cfg(target_os = "freebsd")]
+    fn move_no_replace(&self, from: &str, to: &str) -> Result<()> {
+        use std::os::fd::AsRawFd as _;
+        validate_private_basename(from)?;
+        validate_private_basename(to)?;
+        let from = CString::new(from)?;
+        let to = CString::new(to)?;
+        let directory = self.directory_handle.as_raw_fd();
+        if unsafe { libc::linkat(directory, from.as_ptr(), directory, to.as_ptr(), 0) } != 0
+            || unsafe { libc::unlinkat(directory, from.as_ptr(), 0) } != 0
+        {
+            return Err(std::io::Error::last_os_error())
+                .context("moving private entry without replacement");
+        }
+        Ok(())
+    }
+
+    #[cfg(not(any(
+        target_os = "macos",
+        target_os = "linux",
+        target_os = "android",
+        target_os = "freebsd"
+    )))]
     fn move_no_replace(&self, _from: &str, _to: &str) -> Result<()> {
         bail!("exclusive endpoint retirement is unsupported on this platform")
     }
@@ -3264,8 +3286,87 @@
         validate_linux_process_status(&status, pid, PrivateDirectory::current_user_id())?;
         Ok(format!("linux:{}:{start}", linux_boot_id()?))
     }
-    #[cfg(not(any(target_os = "macos", target_os = "linux", target_os = "android")))]
+    #[cfg(target_os = "freebsd")]
+    {
+        let (boot_id, boot_time) = freebsd_boot_identity()?;
+        let mut mib = [
+            libc::CTL_KERN,
+            libc::KERN_PROC,
+            libc::KERN_PROC_PID,
+            i32::try_from(pid)?,
+        ];
+        let mut info = std::mem::MaybeUninit::<libc::kinfo_proc>::zeroed();
+        let size = std::mem::size_of::<libc::kinfo_proc>();
+        let mut length = size;
+        let result = unsafe {
+            libc::sysctl(
+                mib.as_mut_ptr(),
+                4,
+                info.as_mut_ptr().cast(),
+                &mut length,
+                std::ptr::null(),
+                0,
+            )
+        };
+        if result != 0 {
+            return Err(std::io::Error::last_os_error())
+                .context("local process creation identity unavailable");
+        }
+        let info = unsafe { info.assume_init() };
+        anyhow::ensure!(
+            length == size && usize::try_from(info.ki_structsize).ok() == Some(size),
+            "local process creation identity unavailable"
+        );
+        anyhow::ensure!(
+            u32::try_from(info.ki_pid).ok() == Some(pid)
+                && info.ki_uid == PrivateDirectory::current_user_id(),
+            "local process principal changed"
+        );
+        anyhow::ensure!(
+            freebsd_boot_identity()? == (boot_id.clone(), boot_time),
+            "kernel boot time changed during process query"
+        );
+        let start = i128::from(info.ki_start.tv_sec) * 1_000_000
+            + i128::from(info.ki_start.tv_usec)
+            - boot_time;
+        Ok(format!("freebsd:{boot_id}:{start}"))
+    }
+    #[cfg(not(any(
+        target_os = "macos",
+        target_os = "linux",
+        target_os = "android",
+        target_os = "freebsd"
+    )))]
     bail!("local process generation authentication unsupported on this platform")
+}
+
+#[cfg(target_os = "freebsd")]
+fn freebsd_boot_identity() -> Result<(String, i128)> {
+    fn read<T>(name: &std::ffi::CStr) -> Result<T> {
+        let mut value = std::mem::MaybeUninit::<T>::zeroed();
+        let size = std::mem::size_of::<T>();
+        let mut length = size;
+        let result = unsafe {
+            libc::sysctlbyname(
+                name.as_ptr(),
+                value.as_mut_ptr().cast(),
+                &mut length,
+                std::ptr::null(),
+                0,
+            )
+        };
+        anyhow::ensure!(
+            result == 0 && length == size,
+            "kernel boot identity unavailable"
+        );
+        Ok(unsafe { value.assume_init() })
+    }
+    let id = u128::from_be_bytes(read::<[u8; 16]>(c"kern.boot_id")?);
+    let time = read::<libc::timeval>(c"kern.boottime")?;
+    Ok((
+        format!("{id:032x}"),
+        i128::from(time.tv_sec) * 1_000_000 + i128::from(time.tv_usec),
+    ))
 }
 
 #[cfg(any(target_os = "linux", target_os = "android"))]
