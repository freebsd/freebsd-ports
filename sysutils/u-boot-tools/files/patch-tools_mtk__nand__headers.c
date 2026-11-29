--- tools/mtk_nand_headers.c.orig	2025-10-06 19:13:09 UTC
+++ tools/mtk_nand_headers.c
@@ -552,8 +552,8 @@ static int mtk_nand_header_hsm_info(const void *ptr,
 {
 	union hsm_nand_boot_header *nh = (union hsm_nand_boot_header *)ptr;
 
-	info->page_size = le16_to_cpu(nh->page_size);
-	info->spare_size = le16_to_cpu(nh->spare_size);
+	info->page_size = le32_to_cpu(nh->page_size);
+	info->spare_size = le32_to_cpu(nh->spare_size);
 	info->gfh_offset = info->page_size;
 	info->snfi = true;
 
@@ -565,8 +565,8 @@ static int mtk_nand_header_spim_info(const void *ptr,
 {
 	union spim_nand_boot_header *nh = (union spim_nand_boot_header *)ptr;
 
-	info->page_size = le16_to_cpu(nh->page_size);
-	info->spare_size = le16_to_cpu(nh->spare_size);
+	info->page_size = le32_to_cpu(nh->page_size);
+	info->spare_size = le32_to_cpu(nh->spare_size);
 	info->gfh_offset = info->page_size;
 	info->snfi = false;
 
@@ -645,6 +645,7 @@ static uint32_t mtk_nand_header_put_spim(const struct 
 	memcpy(ptr, hdr_nand->spim, sizeof(*hdr_nand->spim));
 
 	crc = crc16(ptr, 0x4e);
+	crc = cpu_to_le16(crc);
 	memcpy(ptr + 0x4e, &crc, sizeof(uint16_t));
 
 	return 0;
