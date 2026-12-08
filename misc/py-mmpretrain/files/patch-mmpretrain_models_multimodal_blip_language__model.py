--- mmpretrain/models/multimodal/blip/language_model.py.orig	2024-01-04 12:43:27 UTC
+++ mmpretrain/models/multimodal/blip/language_model.py
@@ -15,11 +15,20 @@ try:
         BaseModelOutputWithPastAndCrossAttentions,
         BaseModelOutputWithPoolingAndCrossAttentions,
         CausalLMOutputWithCrossAttentions)
-    from transformers.modeling_utils import (PreTrainedModel,
-                                             apply_chunking_to_forward,
-                                             find_pruneable_heads_and_indices,
-                                             prune_linear_layer)
+    from transformers.modeling_utils import PreTrainedModel
+    from transformers.pytorch_utils import prune_linear_layer
     from transformers.models.bert.configuration_bert import BertConfig
+    try:
+        from transformers.modeling_utils import apply_chunking_to_forward
+    except ImportError:
+        from transformers.pytorch_utils import apply_chunking_to_forward
+    try:
+        from transformers.modeling_utils import find_pruneable_heads_and_indices
+    except ImportError:
+        try:
+            from transformers.pytorch_utils import find_pruneable_heads_and_indices
+        except ImportError:
+            find_pruneable_heads_and_indices = None
 except:
     ACT2FN = None
     BaseModelOutputWithPastAndCrossAttentions = None
