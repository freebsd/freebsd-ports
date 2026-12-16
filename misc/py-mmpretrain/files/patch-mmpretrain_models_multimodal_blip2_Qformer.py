--- mmpretrain/models/multimodal/blip2/Qformer.py.orig	2026-12-08 03:50:55 UTC
+++ mmpretrain/models/multimodal/blip2/Qformer.py
@@ -13,7 +13,10 @@ from transformers.modeling_outputs import (
     BaseModelOutputWithPastAndCrossAttentions,
     BaseModelOutputWithPoolingAndCrossAttentions,
     CausalLMOutputWithCrossAttentions)
-from transformers.modeling_utils import apply_chunking_to_forward
+try:
+    from transformers.modeling_utils import apply_chunking_to_forward
+except ImportError:
+    from transformers.pytorch_utils import apply_chunking_to_forward
 from transformers.models.bert.configuration_bert import BertConfig
 from transformers.utils import logging
 
