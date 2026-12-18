-- Adapt to numcodecs 0.17.x where blosc.cbuffer_metainfo and
-- blosc.cbuffer_sizes were renamed to private names.
--- hsds/util/storUtil.py.orig
+++ hsds/util/storUtil.py
@@ -205,11 +205,11 @@
         # first check if this was compressed with blosc
         # returns typesize, isshuffle, and memcopied
         max_size = _maxUncompressedSize(dtype, chunk_shape)
-        blosc_metainfo = codecs.blosc.cbuffer_metainfo(data)
+        blosc_metainfo = codecs.blosc._cbuffer_metainfo(data)
         if blosc_metainfo[0] > 0:
             log.info(f"blosc compressed data for {len(data)} bytes")
             # the header declares the decoded size; refuse before allocating it
-            nbytes = codecs.blosc.cbuffer_sizes(data)[0]
+            nbytes = codecs.blosc._cbuffer_sizes(data)[0]
             if nbytes > max_size:
                 log.error(f"blosc data would decompress to {nbytes} bytes, max is {max_size}")
                 raise HTTPInternalServerError()
