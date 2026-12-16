--- tools/fiptool/fiptool.c.orig	2026-10-16 07:05:43 UTC
+++ tools/fiptool/fiptool.c
@@ -294,6 +294,39 @@ static void uuid_from_str(uuid_t *u, const char *s)
 		log_errx("Invalid UUID: %s", s);
 }
 
+/*
+ * The integers of the ToC are little-endian in the FIP. Swapping the bytes is
+ * its own inverse, so the same functions convert them in both directions.
+ */
+static uint64_t toc_le(const void *field, size_t len)
+{
+	const unsigned char *p = field;
+	uint64_t v = 0;
+
+	while (len-- > 0)
+		v = (v << 8) | p[len];
+
+	return v;
+}
+
+static void toc_header_le(fip_toc_header_t *toc_header)
+{
+	toc_header->name = (uint32_t)toc_le(&toc_header->name,
+	    sizeof(toc_header->name));
+	toc_header->serial_number = (uint32_t)toc_le(&toc_header->serial_number,
+	    sizeof(toc_header->serial_number));
+	toc_header->flags = toc_le(&toc_header->flags,
+	    sizeof(toc_header->flags));
+}
+
+static void toc_entry_le(fip_toc_entry_t *toc_entry)
+{
+	toc_entry->offset_address = toc_le(&toc_entry->offset_address,
+	    sizeof(toc_entry->offset_address));
+	toc_entry->size = toc_le(&toc_entry->size, sizeof(toc_entry->size));
+	toc_entry->flags = toc_le(&toc_entry->flags, sizeof(toc_entry->flags));
+}
+
 static int parse_fip(const char *filename, fip_toc_header_t *toc_header_out)
 {
 	struct BLD_PLAT_STAT st;
@@ -331,6 +364,7 @@ static int parse_fip(const char *filename, fip_toc_hea
 	toc_header = (fip_toc_header_t *)buf;
 	toc_entry = (fip_toc_entry_t *)(toc_header + 1);
 
+	toc_header_le(toc_header);
 	if (toc_header->name != TOC_HEADER_NAME)
 		log_errx("%s is not a FIP file", filename);
 
@@ -349,6 +383,8 @@ static int parse_fip(const char *filename, fip_toc_hea
 			break;
 		}
 
+		toc_entry_le(toc_entry);
+
 		/*
 		 * Build a new image out of the ToC entry and add it to the
 		 * table of images.
@@ -553,6 +589,7 @@ static int pack_images(const char *filename, uint64_t 
 	toc_header->name = TOC_HEADER_NAME;
 	toc_header->serial_number = TOC_HEADER_SERIAL_NUMBER;
 	toc_header->flags = toc_flags;
+	toc_header_le(toc_header);
 
 	toc_entry = (fip_toc_entry_t *)(toc_header + 1);
 
@@ -565,7 +602,9 @@ static int pack_images(const char *filename, uint64_t 
 		payload_size += image->toc_e.size;
 		entry_offset = (entry_offset + align - 1) & ~(align - 1);
 		image->toc_e.offset_address = entry_offset;
-		*toc_entry++ = image->toc_e;
+		*toc_entry = image->toc_e;
+		toc_entry_le(toc_entry);
+		toc_entry++;
 		entry_offset += image->toc_e.size;
 	}
 
@@ -576,6 +615,8 @@ static int pack_images(const char *filename, uint64_t 
 	 */
 	memset(toc_entry, 0, sizeof(*toc_entry));
 	toc_entry->offset_address = (entry_offset + align - 1) & ~(align - 1);
+	pad_size = toc_entry->offset_address - entry_offset;
+	toc_entry_le(toc_entry);
 
 	/* Generate the FIP file. */
 	fp = fopen(filename, "wb");
@@ -604,7 +645,6 @@ static int pack_images(const char *filename, uint64_t 
 	if (fseek(fp, entry_offset, SEEK_SET))
 		log_errx("Failed to set file position");
 
-	pad_size = toc_entry->offset_address - entry_offset;
 	while (pad_size--)
 		fputc(0x0, fp);
 
