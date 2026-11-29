--- tools/mtk_image.c.orig	2025-10-06 19:13:09 UTC
+++ tools/mtk_image.c
@@ -278,7 +278,7 @@ static int mtk_image_verify_gfh(struct gfh_header *gfh
 	if (strcmp(gfh->file_info.name, GFH_FILE_INFO_NAME))
 		return -1;
 
-	if (le32_to_cpu(gfh->file_info.flash_type) != type)
+	if (gfh->file_info.flash_type != type)
 		return -1;
 
 	if (print)
@@ -572,9 +572,9 @@ static void put_ghf_header(struct gfh_header *gfh, int
 	gfh->file_info.load_addr = cpu_to_le32(load_addr - sizeof(*gfh));
 	gfh->file_info.total_size = cpu_to_le32(file_size - dev_hdr_size);
 	gfh->file_info.max_size = cpu_to_le32(file_size);
-	gfh->file_info.hdr_size = sizeof(*gfh);
-	gfh->file_info.sig_size = SHA256_SUM_LEN;
-	gfh->file_info.jump_offset = sizeof(*gfh);
+	gfh->file_info.hdr_size = cpu_to_le32(sizeof(*gfh));
+	gfh->file_info.sig_size = cpu_to_le32(SHA256_SUM_LEN);
+	gfh->file_info.jump_offset = cpu_to_le32(sizeof(*gfh));
 	gfh->file_info.processed = cpu_to_le32(1);
 
 	/* GFH_BL_INFO header */
