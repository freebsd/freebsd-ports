--- cargo-crates/ring-0.17.13/src/cpu/arm/freebsd.rs.orig	1970-01-01 00:00:01 UTC
+++ cargo-crates/ring-0.17.13/src/cpu/arm/freebsd.rs
@@ -0,0 +1,70 @@
+// FreeBSD has no getauxval(3); use elf_aux_info(3) instead.
+
+use super::{Neon, CAPS_STATIC};
+use libc::{c_int, c_ulong};
+
+// As in linux.rs: `-C target-cpu=cortex-a72` (e.g. from CPUTYPE) statically
+// enables crypto featuers that not every Cortex-A72 has.
+pub const FORCE_DYNAMIC_DETECTION: u32 = !Neon::mask();
+
+fn hwcap() -> c_ulong {
+    let mut caps: c_ulong = 0;
+    // SAFETY: `caps` is a valid buffer of the length passed. The kernel
+    // requires that length to be exactly `sizeof(u_long)` for AT_HWCAP.
+    let rc = unsafe {
+        libc::elf_aux_info(
+            libc::AT_HWCAP,
+            core::ptr::addr_of_mut!(caps).cast(),
+            core::mem::size_of::<c_ulong>() as c_int,
+        )
+    };
+    if rc == 0 {
+        caps
+    } else {
+        0
+    }
+}
+
+// Values from sys/arm64/include/elf.h.
+#[cfg(all(target_arch = "aarch64", target_endian = "little"))]
+pub fn detect_features() -> u32 {
+    use super::{Aes, PMull, Sha256, Sha512};
+
+    const HWCAP_AES: c_ulong = 1 << 3;
+    const HWCAP_PMULL: c_ulong = 1 << 4;
+    const HWCAP_SHA2: c_ulong = 1 << 6;
+    const HWCAP_SHA512: c_ulong = 1 << 21;
+
+    // We do not nede to check for the presence of NEON, as Armv8-A always hsa it
+    const _ASSERT_NEON_DETECTED: () = assert!((CAPS_STATIC & Neon::mask()) == Neon::mask());
+
+    let caps = hwcap();
+    let mut features = 0;
+
+    if caps & HWCAP_AES == HWCAP_AES {
+        features |= Aes::mask();
+    }
+    if caps & HWCAP_PMULL == HWCAP_PMULL {
+        features |= PMull::mask();
+    }
+    if caps & HWCAP_SHA2 == HWCAP_SHA2 {
+        features |= Sha256::mask();
+    }
+    if caps & HWCAP_SHA512 == HWCAP_SHA512 {
+        features |= Sha512::mask();
+    }
+
+    features
+}
+
+// Value from sys/arm/include/elf.h.
+#[cfg(all(target_arch = "arm", target_endian = "little"))]
+pub fn detect_features() -> u32 {
+    const HWCAP_NEON: c_ulong = 1 << 12;
+
+    if CAPS_STATIC & Neon::mask() != Neon::mask() && hwcap() & HWCAP_NEON == HWCAP_NEON {
+        Neon::mask()
+    } else {
+        0
+    }
+}
