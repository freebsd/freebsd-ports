-- Support Lean 4 .olean header version 4 (introduced in Lean 4.37) and fix
-- compression for non-8-byte-aligned constructor objects from Lean >= 4.33.
-- Version 4 files have an additional data_size field and closure sections;
-- files without closures are compressed with updated Expr hash computation.
-- Also fix a missing expr_hash_v2 argument in a decompressor call site.
-- Based on upstream PR https://github.com/digama0/leangz/pull/23.

--- src/lgz.rs.orig	2026-12-19 00:05:55 UTC
+++ src/lgz.rs
@@ -42,6 +42,7 @@ enum OLeanVersion {
   V0,
   V1,
   V2,
+  V4,
 }
 
 #[repr(C, align(8))]
@@ -122,7 +123,7 @@ fn parse_as_v0(olean: &[u8]) -> (Header, &[u8]) {
   assert_eq!(&header.magic, b"oleanfile!!!!!!!");
   let base = header.base.get();
   let offset = base + size_of::<HeaderV0>() as u64;
-  let cfg = Config { use_gmp: use_gmp(false) };
+  let cfg = Config { use_gmp: use_gmp(false), expr_hash_v2: false };
   let lean_version = LeanVersion::UNKNOWN;
   let vheader = VHeader { lean_version, githash: [0; 40] };
   (Header { cfg, vheader, base, root: header.root.get(), offset }, rest)
@@ -177,7 +178,7 @@ fn parse_as_v1(olean: &[u8]) -> (Header, &[u8]) {
   let offset = base + size_of::<HeaderV1>() as u64;
   let mut githash = [0; 40];
   githash.copy_from_slice(&header.githash);
-  let cfg = Config { use_gmp: use_gmp(mac_v1_use_gmp(&header.githash)) };
+  let cfg = Config { use_gmp: use_gmp(mac_v1_use_gmp(&header.githash)), expr_hash_v2: false };
   let lean_version = LeanVersion::UNKNOWN;
   let vheader = VHeader { lean_version, githash };
   (Header { cfg, vheader, base, root: header.root.get(), offset }, rest)
@@ -204,36 +205,102 @@ fn parse_as_v2(olean: &[u8]) -> (Header, &[u8]) {
   let offset = base + size_of::<HeaderV2>() as u64;
   let mut githash = [0; 40];
   githash.copy_from_slice(&header.githash);
-  let cfg = Config { use_gmp: header.flags != 0 };
+  let cfg = Config { use_gmp: header.flags != 0, expr_hash_v2: false };
   let lean_version = LeanVersion::parse(&header.lean_version);
   let vheader = VHeader { lean_version, githash };
   (Header { cfg, vheader, base, root: header.root.get(), offset }, rest)
 }
 
-fn sniff_olean_version(olean: &[u8]) -> OLeanVersion {
+/// Since version 4 (Lean 4.37), the compacted data is preceded by its size and followed by
+/// sections that record closures. `compress` supports only files without closures, where
+/// these sections are 8 zero bytes: no closure offsets and no libraries.
+#[repr(C, align(8))]
+#[derive(KnownLayout, Immutable, FromBytes)]
+struct HeaderV4 {
+  magic: [u8; 5],
+  version: u8,
+  flags: u8,
+  lean_version: [u8; 33],
+  githash: [u8; 40],
+  base: U64<ZLE>,
+  data_size: U64<ZLE>,
+  root: U64<ZLE>,
+}
+
+/// The bytes following the compacted data in a version 4 `.olean` without closures.
+const V4_TRAILER: [u8; 8] = [0; 8];
+
+/// The objects of a version 4 `.olean` (after the root pointer), if it has no closures.
+fn v4_objects(olean: &[u8]) -> Option<&[u8]> {
+  let (header, rest) = Ref::<_, HeaderV4>::from_prefix(olean).ok()?;
+  let data_size = usize::try_from(header.data_size.get()).ok()?;
+  let objects_size = data_size.checked_sub(size_of::<u64>())?;
+  let (objects, trailer) = rest.split_at_checked(objects_size)?;
+  (trailer == V4_TRAILER).then_some(objects)
+}
+
+fn parse_as_v4(olean: &[u8]) -> (Header, &[u8]) {
+  let (header, _) = Ref::<_, HeaderV4>::from_prefix(olean).expect("bad header");
+  assert_eq!(&header.magic, b"olean");
+  assert_eq!(header.version, 4);
+  assert_eq!(header.flags & !1, 0);
+  let rest = v4_objects(olean).expect("unsupported .olean: contains closures");
+  let base = header.base.get();
+  let offset = base + size_of::<HeaderV4>() as u64;
+  let mut githash = [0; 40];
+  githash.copy_from_slice(&header.githash);
+  let cfg = Config { use_gmp: header.flags != 0, expr_hash_v2: true };
+  let lean_version = LeanVersion::parse(&header.lean_version);
+  let vheader = VHeader { lean_version, githash };
+  (Header { cfg, vheader, base, root: header.root.get(), offset }, rest)
+}
+
+fn try_sniff_olean_version(olean: &[u8]) -> Option<OLeanVersion> {
   if Ref::<_, HeaderV0>::from_prefix(olean)
     .is_ok_and(|(header, _)| header.magic == *b"oleanfile!!!!!!!")
   {
-    return OLeanVersion::V0
+    return Some(OLeanVersion::V0)
   }
-  match Ref::<_, HeaderV1>::from_prefix(olean).expect("bad header").0.version {
-    1 => OLeanVersion::V1,
-    2 => OLeanVersion::V2,
-    v => panic!("unexpected olean version: {v}"),
+  match Ref::<_, HeaderV1>::from_prefix(olean).ok()?.0.version {
+    1 => Some(OLeanVersion::V1),
+    2 => Some(OLeanVersion::V2),
+    4 => Some(OLeanVersion::V4),
+    _ => None,
   }
 }
 
+fn sniff_olean_version(olean: &[u8]) -> OLeanVersion {
+  try_sniff_olean_version(olean).unwrap_or_else(|| {
+    let version = Ref::<_, HeaderV1>::from_prefix(olean).expect("bad header").0.version;
+    panic!("unexpected olean version: {version}")
+  })
+}
+
+/// Whether `compress` can handle this `.olean`: it must have a known version and, since
+/// version 4, contain no closures.
+pub fn is_supported(olean: &[u8]) -> bool {
+  match try_sniff_olean_version(olean) {
+    None => false,
+    Some(OLeanVersion::V4) => v4_objects(olean).is_some(),
+    Some(_) => true,
+  }
+}
+
 fn parse_olean_header(version: OLeanVersion, olean: &[u8]) -> (Header, &[u8]) {
   match version {
     OLeanVersion::V0 => parse_as_v0(olean),
     OLeanVersion::V1 => parse_as_v1(olean),
     OLeanVersion::V2 => parse_as_v2(olean),
+    OLeanVersion::V4 => parse_as_v4(olean),
   }
 }
 
 #[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
 struct Config {
   use_gmp: bool,
+  /// Whether `Expr` data uses the hashes introduced in Lean 4.37 (leanprover/lean4#16107 and,
+  /// for `Nat` literals, leanprover/lean4#16146).
+  expr_hash_v2: bool,
 }
 
 pub fn compress(oleans: &[&[u8]], outfile: impl Write) {
@@ -307,8 +374,8 @@ pub fn compress(oleans: &[&[u8]], outfile: impl Write)
       w.file.write_u64::<LE>(olean.len() as u64).unwrap();
       w.file.write_all(&githash).unwrap();
     }
-    OLeanVersion::V2 => {
-      w.file.write_all(&MAGIC2).unwrap();
+    OLeanVersion::V2 | OLeanVersion::V4 => {
+      w.file.write_all(if version == OLeanVersion::V4 { &MAGIC3 } else { &MAGIC2 }).unwrap();
       w.file.write_u32::<LE>((base >> 16) as u32).unwrap();
       w.file.write_u64::<LE>(end - base).unwrap();
       w.file.write_all(&githash).unwrap();
@@ -460,7 +527,7 @@ fn on_subobjs(cfg: Config, buf: &[u8], pos0: usize, mu
     tag::RESERVED => panic!("reserved"),
     _ctor => {
       let len_except_sfields = 8 + 8 * header.num_fields as usize;
-      assert!(len_except_sfields <= header.cs_sz.get() as usize && header.cs_sz.get() & 7 == 0);
+      assert!(len_except_sfields <= header.cs_sz.get() as usize); // Lean >= 4.33 uses non-8-byte-aligned ctor sizes
       on_array_subobjs(buf, header.num_fields.into(), pos, f);
       pos0 + header.cs_sz.get() as usize
     }
@@ -491,6 +558,7 @@ pub(crate) const MAGIC2: [u8; 4] = *b"LGZ2";
 pub(crate) const MAGIC0: [u8; 4] = *b"LGZ!";
 pub(crate) const MAGIC1: [u8; 4] = *b"LGZ1";
 pub(crate) const MAGIC2: [u8; 4] = *b"LGZ2";
+pub(crate) const MAGIC3: [u8; 4] = *b"LGZ3";
 
 // These are valid in normal and exprish mode
 pub(crate) const UINT0: u8 = 0xd0;
@@ -520,7 +588,7 @@ pub(crate) mod exprish {
 
 // only valid in exprish mode
 pub(crate) mod exprish {
-  use super::mix_hash;
+  use super::{mix_hash, mix_hash32};
 
   pub(crate) const NORMAL: u8 = 0x20;
 
@@ -603,36 +671,53 @@ pub(crate) mod exprish {
   pub(crate) const fn expr_mvar_data(hash: u64) -> u64 {
     pack_expr_data(mix_hash(17, mix_hash(0, hash)), 0, 0, 2)
   }
-  pub(crate) const fn expr_mdata_data(data: u64) -> u64 {
+  // The functions taking `v2` compute the hashes introduced in Lean 4.37 (leanprover/lean4#16107)
+  // if it is set, and the older ones otherwise.
+  pub(crate) const fn expr_mdata_data(v2: bool, data: u64) -> u64 {
     let (h, bvars, depth, bits) = unpack_expr_data(data);
-    let h = mix_hash(depth as u64 + 1, h);
+    let h = if v2 { mix_hash32(19, h as u32) as u64 } else { mix_hash(depth as u64 + 1, h) };
     pack_expr_data(h, bvars, depth.saturating_add(1), bits)
   }
-  pub(crate) const fn expr_proj_data(hash1: u64, num2: u64, data3: u64) -> u64 {
+  pub(crate) const fn expr_proj_data(v2: bool, hash1: u64, num2: u64, data3: u64) -> u64 {
     let (h, bvars, depth, bits) = unpack_expr_data(data3);
-    let h = mix_hash(depth as u64 + 1, mix_hash(hash1, mix_hash(num2, h)));
+    let h = if v2 {
+      mix_hash32(mix_hash(23, mix_hash(hash1, num2)) as u32, h as u32) as u64
+    } else {
+      mix_hash(depth as u64 + 1, mix_hash(hash1, mix_hash(num2, h)))
+    };
     pack_expr_data(h, bvars, depth.saturating_add(1), bits)
   }
-  pub(crate) fn expr_app_data(data1: u64, data2: u64) -> u64 {
+  pub(crate) fn expr_app_data(v2: bool, data1: u64, data2: u64) -> u64 {
     let (_, bvars1, depth1, bits1) = unpack_expr_data(data1);
     let (_, bvars2, depth2, bits2) = unpack_expr_data(data2);
     let depth = depth1.max(depth2).saturating_add(1);
-    pack_expr_data(mix_hash(data1, data2), bvars1.max(bvars2), depth, bits1 | bits2)
+    let h = if v2 { mix_hash32(data1 as u32, data2 as u32) as u64 } else { mix_hash(data1, data2) };
+    pack_expr_data(h, bvars1.max(bvars2), depth, bits1 | bits2)
   }
-  pub(crate) fn expr_binder_data(data1: u64, data2: u64) -> u64 {
+  pub(crate) fn expr_binder_data(v2: bool, forall: bool, data1: u64, data2: u64) -> u64 {
     let (h1, bvars1, depth1, bits1) = unpack_expr_data(data1);
     let (h2, bvars2, depth2, bits2) = unpack_expr_data(data2);
     let depth = depth1.max(depth2);
-    let h = mix_hash(depth as u64 + 1, mix_hash(h1, h2));
+    let h = if v2 {
+      let salt = if forall { 31 } else { 29 };
+      mix_hash32(mix_hash32(salt, h1 as u32), h2 as u32) as u64
+    } else {
+      mix_hash(depth as u64 + 1, mix_hash(h1, h2))
+    };
     let bvars = bvars1.max(bvars2.saturating_sub(1));
     pack_expr_data(h, bvars, depth.saturating_add(1), bits1 | bits2)
   }
-  pub(crate) fn expr_let_data(data1: u64, data2: u64, data3: u64) -> u64 {
+  pub(crate) fn expr_let_data(v2: bool, non_dep: bool, data1: u64, data2: u64, data3: u64) -> u64 {
     let (h1, bvars1, depth1, bits1) = unpack_expr_data(data1);
     let (h2, bvars2, depth2, bits2) = unpack_expr_data(data2);
     let (h3, bvars3, depth3, bits3) = unpack_expr_data(data3);
     let depth = depth1.max(depth2).max(depth3);
-    let h = mix_hash(depth as u64 + 1, mix_hash(h1, mix_hash(h2, h3)));
+    let h = if v2 {
+      let salt = if non_dep { 41 } else { 37 };
+      mix_hash32(mix_hash32(mix_hash32(salt, h1 as u32), h2 as u32), h3 as u32) as u64
+    } else {
+      mix_hash(depth as u64 + 1, mix_hash(h1, mix_hash(h2, h3)))
+    };
     let bvars = bvars1.max(bvars2).max(bvars3.saturating_sub(1));
     pack_expr_data(h, bvars, depth.saturating_add(1), bits1 | bits2 | bits3)
   }
@@ -676,6 +761,17 @@ pub const fn mix_hash(mut h: u64, mut k: u64) -> u64 {
   h
 }
 
+/// `lean_uint32_mix_hash`: the block step of `MurmurHash3_x86_32`, except that the rotation of `k`
+/// is replaced with `k ^= k >> 15`.
+pub const fn mix_hash32(mut h: u32, mut k: u32) -> u32 {
+  k = k.wrapping_mul(0xcc9e2d51);
+  k ^= k >> 15;
+  k = k.wrapping_mul(0x1b873593);
+  h ^= k;
+  h = h.rotate_left(13);
+  h.wrapping_mul(5).wrapping_add(0xe6546b64)
+}
+
 pub fn str_hash(bytes: &[u8]) -> u64 {
   const M: u64 = 0xc6a4a7935bd1e995;
   const R: u64 = 47;
@@ -823,12 +919,42 @@ fn get_expr_data(buf: &[u8], offset: u64, ptr: u64) ->
   }
   None
 }
+/// `Literal.natHash` (leanprover/lean4#16146): the number itself if it is below 2^64, and
+/// otherwise its 64-bit words `w₀, …, wₖ` (with `wₖ ≠ 0`) combined as `mix(… mix(w₀, w₁) …, wₖ)`.
+fn get_nat_lit_hash(cfg: Config, buf: &[u8], offset: u64, ptr: u64) -> Option<u64> {
+  if ptr & 1 == 1 {
+    return Some(ptr >> 1)
+  }
+  let (header, pos) = parse::<ObjHeader>(buf, (ptr - offset) as usize);
+  if header.tag != tag::MPZ {
+    return None
+  }
+  let mut words: Vec<u64> = if cfg.use_gmp {
+    let (_capacity, pos) = parse_u32(buf, pos);
+    let (sign_size, pos) = parse_i32(buf, pos);
+    let (_limbs_ptr, pos) = parse_u64(buf, pos);
+    (0..sign_size.unsigned_abs() as usize).map(|i| parse_u64(buf, pos + 8 * i).0).collect()
+  } else {
+    let (_sign, pos) = parse_u64(buf, pos);
+    let (size, pos) = parse_u64(buf, pos);
+    let (_digits_ptr, pos) = parse_u64(buf, pos);
+    let digit = |i: u64| if i < size { parse_u32(buf, pos + 4 * i as usize).0 as u64 } else { 0 };
+    (0..size.div_ceil(2)).map(|i| digit(2 * i) | digit(2 * i + 1) << 32).collect()
+  };
+  while words.last() == Some(&0) {
+    words.pop();
+  }
+  let (&first, rest) = words.split_first()?;
+  Some(rest.iter().fold(first, |h, &w| mix_hash(h, w)))
+}
+
 fn get_lit_hash(cfg: Config, buf: &[u8], offset: u64, ptr: u64) -> Option<u64> {
   if ptr & 1 != 0 {
     return None
   }
   let (header, pos) = parse::<ObjHeader>(buf, (ptr - offset) as usize);
   match header.tag {
+    0 if cfg.expr_hash_v2 => get_nat_lit_hash(cfg, buf, offset, parse_u64(buf, pos).0),
     0 => get_num_hash(cfg, buf, offset, parse_u64(buf, pos).0),
     1 => get_str_hash(buf, offset, parse_u64(buf, pos).0),
     _ => None,
@@ -947,7 +1073,9 @@ impl<W: Write> LgzWriter<'_, W> {
           let (ptr2, pos) = parse_u64(self.buf, pos);
           let Some(data1) = get_expr_data(self.buf, self.offset, ptr1) else { break };
           let Some(data2) = get_expr_data(self.buf, self.offset, ptr2) else { break };
-          if exprish::expr_app_data(data1, data2) == parse_u64(self.buf, pos).0 {
+          if exprish::expr_app_data(self.cfg.expr_hash_v2, data1, data2)
+            == parse_u64(self.buf, pos).0
+          {
             ptr = Some(ptr1);
             stack.push(ptr2);
             if ptr1 & 1 == 0 && !self.is_reused(ptr1) {
@@ -960,7 +1088,7 @@ impl<W: Write> LgzWriter<'_, W> {
           #[cfg(feature = "debug")]
           panic!(
             "{_p0}: failed app data: {data1:x} + {data2:x} = {:x} != {:x}",
-            exprish::expr_app_data(data1, data2),
+            exprish::expr_app_data(self.cfg.expr_hash_v2, data1, data2),
             parse_u64(self.buf, pos).0,
           )
         }
@@ -1158,7 +1286,9 @@ impl<W: Write> LgzWriter<'_, W> {
         let (bi, _) = parse_u64(self.buf, pos);
         let data1 = get_expr_data(self.buf, self.offset, ty)?;
         let data2 = get_expr_data(self.buf, self.offset, body)?;
-        if exprish::expr_binder_data(data1, data2) == data && bi & !3 == 0 {
+        if exprish::expr_binder_data(self.cfg.expr_hash_v2, ctor == 7, data1, data2) == data
+          && bi & !3 == 0
+        {
           self.write_op(mode, LgzMode::Exprish, (ctor << 2) + bi as u8);
           self.write_obj(name, LgzMode::Exprish);
           self.write_obj(ty, LgzMode::Exprish);
@@ -1168,7 +1298,7 @@ impl<W: Write> LgzWriter<'_, W> {
         #[cfg(feature = "debug")]
         panic!(
           "{_p0}: failed binder data: {data1:x} + {data2:x} = {:x} != {data:x}",
-          exprish::expr_binder_data(data1, data2),
+          exprish::expr_binder_data(self.cfg.expr_hash_v2, ctor == 7, data1, data2),
         )
       }
       (8, 4, 2) => {
@@ -1180,6 +1310,8 @@ impl<W: Write> LgzWriter<'_, W> {
         let (data, pos) = parse_u64(self.buf, pos);
         let (non_dep, _) = parse_u64(self.buf, pos);
         if exprish::expr_let_data(
+          self.cfg.expr_hash_v2,
+          non_dep == 1,
           get_expr_data(self.buf, self.offset, ty)?,
           get_expr_data(self.buf, self.offset, value)?,
           get_expr_data(self.buf, self.offset, body)?,
@@ -1215,7 +1347,10 @@ impl<W: Write> LgzWriter<'_, W> {
         // Expr.mdata
         let (ptr1, pos) = parse_u64(self.buf, pos);
         let (ptr2, pos) = parse_u64(self.buf, pos);
-        if exprish::expr_mdata_data(get_expr_data(self.buf, self.offset, ptr2)?)
+        if exprish::expr_mdata_data(
+          self.cfg.expr_hash_v2,
+          get_expr_data(self.buf, self.offset, ptr2)?,
+        )
           == parse_u64(self.buf, pos).0
         {
           self.write_op(mode, LgzMode::Exprish, exprish::EXPR_MDATA);
@@ -1230,6 +1365,7 @@ impl<W: Write> LgzWriter<'_, W> {
         let (ptr2, pos) = parse_u64(self.buf, pos);
         let (ptr3, pos) = parse_u64(self.buf, pos);
         if exprish::expr_proj_data(
+          self.cfg.expr_hash_v2,
           get_name_hash(self.buf, self.offset, ptr1)?,
           get_num_hash(self.cfg, self.buf, self.offset, ptr2)?,
           get_expr_data(self.buf, self.offset, ptr3)?,
@@ -1351,9 +1487,13 @@ impl<W: Write> LgzWriter<'_, W> {
       }
       tag::CLOSURE | tag::STRUCT_ARRAY | tag::EXTERNAL | tag::RESERVED => unreachable!(),
       ctor => {
-        let sfields = (header.cs_sz.get() >> 3) - 1 - (header.num_fields as u16);
+        // Lean >= 4.33 uses non-8-byte-aligned scalar fields; use legacy formula for exprish
+        // path (Lean AST types always have 8-byte-aligned scalars), and round up for general path.
+        let sfields_legacy = (header.cs_sz.get() >> 3).saturating_sub(header.num_fields as u16 + 1);
+        let scalar_bytes = (header.cs_sz.get() as usize).saturating_sub(8 + 8 * header.num_fields as usize);
+        let sfields = ((scalar_bytes + 7) / 8) as u16;
         if !ENABLE_EXPRISH
-          || self.try_write_exprish_ctor(pos, mode, ctor, header.num_fields, sfields).is_none()
+          || self.try_write_exprish_ctor(pos, mode, ctor, header.num_fields, sfields_legacy).is_none()
         {
           if let Some(packed) = pack_ctor(ctor, header.num_fields, sfields) {
             self.write_op(mode, LgzMode::Normal, packed);
@@ -1386,16 +1526,19 @@ impl<W: Write> LgzWriter<'_, W> {
   }
 }
 
+#[derive(PartialEq, Eq)]
 enum LgzVersion {
   V0,
   V1,
   V2,
+  V3,
 }
 
 pub fn decompress(mut infile: impl Read, mut n: usize) -> (Vec<u8>, Vec<Range<usize>>) {
   let mut magic = [0u8; 4];
   infile.read_exact(&mut magic).unwrap();
   let version = match magic {
+    MAGIC3 => LgzVersion::V3,
     MAGIC2 => LgzVersion::V2,
     MAGIC1 => LgzVersion::V1,
     MAGIC0 => LgzVersion::V0,
@@ -1403,7 +1546,7 @@ pub fn decompress(mut infile: impl Read, mut n: usize)
   };
   let base = (infile.read_u32::<LE>().unwrap() as u64) << 16;
   let mut w = LgzDecompressor {
-    cfg: Config { use_gmp: use_gmp(false) },
+    cfg: Config { use_gmp: use_gmp(false), expr_hash_v2: version == LgzVersion::V3 },
     buf: Vec::with_capacity(infile.read_u64::<LE>().unwrap() as usize),
     file: WithPosition { r: infile, pos: 8 },
     offset: base,
@@ -1425,9 +1568,9 @@ pub fn decompress(mut infile: impl Read, mut n: usize)
       w.buf.extend_from_slice(&githash_in);
       w.buf.extend_from_slice(&[0; 2]);
     }
-    LgzVersion::V2 => {
+    LgzVersion::V2 | LgzVersion::V3 => {
       w.buf.extend_from_slice(b"olean");
-      w.buf.push(2);
+      w.buf.push(if version == LgzVersion::V3 { 4 } else { 2 });
       let mut githash_in = [0; 40];
       w.file.read_exact(&mut githash_in).unwrap();
       let flags = w.file.read_u8().unwrap();
@@ -1450,6 +1593,10 @@ pub fn decompress(mut infile: impl Read, mut n: usize)
   }
   let base_pos = w.buf.len();
   w.buf.write_u64::<LE>(base).unwrap();
+  let data_size_pos = w.buf.len();
+  if version == LgzVersion::V3 {
+    w.buf.write_u64::<LE>(0).unwrap(); // fixed below
+  }
   let fixup_pos = w.buf.len();
   w.buf.write_u64::<LE>(0).unwrap(); // fixed below
   let header_size = w.buf.len();
@@ -1458,6 +1605,11 @@ pub fn decompress(mut infile: impl Read, mut n: usize)
   loop {
     let root = w.write_obj();
     LE::write_u64(&mut w.buf[(extra + fixup_pos)..], root);
+    if version == LgzVersion::V3 {
+      let data_size = (w.buf.len() - (extra + fixup_pos)) as u64;
+      LE::write_u64(&mut w.buf[(extra + data_size_pos)..], data_size);
+      w.buf.extend_from_slice(&V4_TRAILER);
+    }
     ranges.push(extra..w.buf.len());
     n -= 1;
     if n == 0 {
@@ -1765,6 +1917,7 @@ impl<R: Read> LgzDecompressor<R> {
         self.write_u64(ptr1);
         self.write_u64(ptr2);
         self.write_u64(exprish::expr_mdata_data(
+          self.cfg.expr_hash_v2,
           get_expr_data(&self.buf, self.offset, ptr2).unwrap(),
         ));
         pos
@@ -1778,6 +1931,7 @@ impl<R: Read> LgzDecompressor<R> {
         self.write_u64(ptr2);
         self.write_u64(ptr3);
         self.write_u64(exprish::expr_proj_data(
+          self.cfg.expr_hash_v2,
           get_name_hash(&self.buf, self.offset, ptr1).unwrap(),
           get_num_hash(self.cfg, &self.buf, self.offset, ptr2).unwrap(),
           get_expr_data(&self.buf, self.offset, ptr3).unwrap(),
@@ -1795,6 +1949,8 @@ impl<R: Read> LgzDecompressor<R> {
         self.write_u64(value);
         self.write_u64(body);
         self.write_u64(exprish::expr_let_data(
+          self.cfg.expr_hash_v2,
+          tag & 1 == 1,
           get_expr_data(&self.buf, self.offset, ty).unwrap(),
           get_expr_data(&self.buf, self.offset, value).unwrap(),
           get_expr_data(&self.buf, self.offset, body).unwrap(),
@@ -1811,6 +1967,8 @@ impl<R: Read> LgzDecompressor<R> {
         self.write_u64(ty);
         self.write_u64(body);
         self.write_u64(exprish::expr_binder_data(
+          self.cfg.expr_hash_v2,
+          tag >> 2 == 7,
           get_expr_data(&self.buf, self.offset, ty).unwrap(),
           get_expr_data(&self.buf, self.offset, body).unwrap(),
         ));
@@ -1825,7 +1983,7 @@ impl<R: Read> LgzDecompressor<R> {
           let ptr2 = self.write_exprish();
           let pos2 = self.write_ctor_header(5, 2, 1);
           let data2 = get_expr_data(&self.buf, self.offset, ptr2).unwrap();
-          data = exprish::expr_app_data(data, data2);
+          data = exprish::expr_app_data(self.cfg.expr_hash_v2, data, data2);
           // println!(
           //   "{:d$}{:x}: app[{d}]({:x}) {:x?}",
           //   "",
@@ -1858,7 +2016,7 @@ impl<R: Read> LgzDecompressor<R> {
           let ptr2 = self.write_exprish();
           let pos2 = self.write_ctor_header(5, 2, 1);
           let data2 = get_expr_data(&self.buf, self.offset, ptr2).unwrap();
-          data = exprish::expr_app_data(data, data2);
+          data = exprish::expr_app_data(self.cfg.expr_hash_v2, data, data2);
           // println!(
           //   "{:d$}{:x}: app[{d}]({:x}) {:x?}",
           //   "",
@@ -2021,5 +2179,55 @@ impl<R: Read> LgzDecompressor<R> {
     //   d = self.depth,
     // );
     pos
+  }
+}
+
+#[cfg(test)]
+mod tests {
+  use super::*;
+
+  /// An `MPZ` object in the GMP layout, with 64-bit limbs.
+  fn gmp_obj(limbs: &[u64]) -> Vec<u8> {
+    let n = limbs.len() as u32;
+    let cs_sz = (((n + 3) << 3) as u16).into();
+    let header = ObjHeader { rc: 0.into(), cs_sz, num_fields: 0, tag: tag::MPZ };
+    let mut buf = header.as_bytes().to_vec();
+    buf.extend_from_slice(&n.to_le_bytes());
+    buf.extend_from_slice(&(n as i32).to_le_bytes());
+    buf.extend_from_slice(&0u64.to_le_bytes());
+    limbs.iter().for_each(|l| buf.extend_from_slice(&l.to_le_bytes()));
+    buf
+  }
+
+  /// An `MPZ` object in Lean's own layout, with 32-bit digits.
+  fn native_obj(digits: &[u32]) -> Vec<u8> {
+    let n = digits.len() as u64;
+    let cs_sz = (((n + 8) << 2) as u16).into();
+    let header = ObjHeader { rc: 0.into(), cs_sz, num_fields: 0, tag: tag::MPZ };
+    let mut buf = header.as_bytes().to_vec();
+    buf.extend_from_slice(&0u64.to_le_bytes());
+    buf.extend_from_slice(&n.to_le_bytes());
+    buf.extend_from_slice(&0u64.to_le_bytes());
+    digits.iter().for_each(|d| buf.extend_from_slice(&d.to_le_bytes()));
+    buf
+  }
+
+  /// `Lean.Literal.natHash` of these numbers, as computed by Lean.
+  #[test]
+  fn nat_lit_hash() {
+    let cases: [(&[u64], &[u32], u64); 4] = [
+      (&[1 << 63], &[0, 1 << 31], 9223372036854775808), // 2^63
+      (&[0, 1], &[0, 0, 1], 18217991133577325693),      // 2^64
+      (&[1, 0, 1], &[1, 0, 0, 0, 1], 3576400244411197041), // 2^128 + 1
+      (&[(1 << 32) + 5, 1], &[5, 1, 1], 12435334367290419516), // 2^64 + 2^32 + 5
+    ];
+    let gmp = Config { use_gmp: true, expr_hash_v2: true };
+    let native = Config { use_gmp: false, expr_hash_v2: true };
+    for (limbs, digits, hash) in cases {
+      assert_eq!(get_nat_lit_hash(gmp, &gmp_obj(limbs), 0, 0), Some(hash));
+      assert_eq!(get_nat_lit_hash(native, &native_obj(digits), 0, 0), Some(hash));
+    }
+    let scalar = (12345 << 1) | 1;
+    assert_eq!(get_nat_lit_hash(gmp, &[], 0, scalar), Some(12345));
   }
 }
