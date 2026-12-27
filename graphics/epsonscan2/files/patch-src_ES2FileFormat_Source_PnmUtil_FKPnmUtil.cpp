--- src/ES2FileFormat/Source/PnmUtil/FKPnmUtil.cpp.orig	2026-11-13 08:55:16 UTC
+++ src/ES2FileFormat/Source/PnmUtil/FKPnmUtil.cpp
@@ -154,7 +154,7 @@ BOOL CFKPnmEncodeUtil::StartEncodingWithData(IFKDestin
 				this, eError = kFKMemError, ES_STRING("memory alloc error"));
 		}
 
-		memcpy(m_cData.GetBufferPtr(), m_pnmHeader.c_str(), sizeof(m_pnmHeader.c_str()));
+		memcpy(m_cData.GetBufferPtr(), m_pnmHeader.c_str(), strlen(m_pnmHeader.c_str()));
 
 		m_rowBytes = ES_IMAGE_INFO::GetESImageBytesPerRow(imageInfo);
 
