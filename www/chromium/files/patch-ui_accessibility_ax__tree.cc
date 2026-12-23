--- ui/accessibility/ax_tree.cc.orig	2026-12-22 13:31:19 UTC
+++ ui/accessibility/ax_tree.cc
@@ -708,7 +708,7 @@ struct AXTreeUpdateState {
   // (crrev.com/c/2892259).
   const raw_ref<const AXTreeUpdate> pending_tree_update;
 
-#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN) || BUILDFLAG(IS_BSD)
   bool should_clear_extra_announcement_nodes = false;
 #endif  // BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN)
 
@@ -875,7 +875,7 @@ bool AXTree::ComputeNodeIsIgnoredChanged(
   return old_node_is_ignored != new_node_is_ignored;
 }
 
-#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN) || BUILDFLAG(IS_BSD)
 ExtraAnnouncementNodes::ExtraAnnouncementNodes(AXNode* root) {
   assertive_node_ = CreateNode("assertive", root);
   polite_node_ = CreateNode("polite", root);
@@ -952,7 +952,7 @@ AXNode* AXTree::GetFromId(AXNodeID id) const {
 
 void AXTree::Destroy() {
   base::ElapsedThreadTimer timer;
-#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN) || BUILDFLAG(IS_BSD)
   ClearExtraAnnouncementNodes();
 #endif  // BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN)
 
@@ -1280,7 +1280,7 @@ bool AXTree::Unserialize(const AXTreeUpdate& update) {
     }
   }
 
-#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN) || BUILDFLAG(IS_BSD)
   if (update_state.should_clear_extra_announcement_nodes &&
       extra_announcement_nodes_) {
     // Notify observers and record both generated IDs for deletion before
@@ -1372,7 +1372,7 @@ bool AXTree::Unserialize(const AXTreeUpdate& update) {
   {
     ScopedTreeUpdateInProgressStateSetter tree_update_in_progress(*this);
 
-#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN) || BUILDFLAG(IS_BSD)
     // Reset extra announcement nodes before node_id_to_clear or UpdateNode can
     // free the previous root, keeping their parent pointers valid throughout.
     if (update_state.should_clear_extra_announcement_nodes &&
@@ -1795,7 +1795,7 @@ bool AXTree::ComputePendingChanges(const AXTreeUpdate&
   // Populate |update_state| with all of the changes that will be performed
   // on the tree during the update.
   int number_of_inline_textboxes = 0;
-#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN) || BUILDFLAG(IS_BSD)
   bool root_in_update = false;
 #endif  // BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN)
   for (const AXNodeData& new_data : update_state->pending_tree_update->nodes) {
@@ -1803,7 +1803,7 @@ bool AXTree::ComputePendingChanges(const AXTreeUpdate&
       RecordError(*update_state, "Node ID is invalid.");
       return false;
     }
-#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN) || BUILDFLAG(IS_BSD)
     if (root_ && new_data.id == root_->id()) {
       root_in_update = true;
     }
@@ -1848,7 +1848,7 @@ bool AXTree::ComputePendingChanges(const AXTreeUpdate&
 
   update_state->pending_update_status = AXTreePendingStructureStatus::kComplete;
 
-#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN) || BUILDFLAG(IS_BSD)
   // Compute after pending_update_status is kComplete because
   // GetPendingDestroyNodeCount() checks that pending structure analysis ended.
   // Latch unconditionally so extra announcement nodes created during
@@ -2299,7 +2299,7 @@ void AXTree::NotifyNodeAttributesWillChange(
                     new_data);
 }
 
-#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN) || BUILDFLAG(IS_BSD)
 void AXTree::ClearExtraAnnouncementNodes() {
   if (!extra_announcement_nodes_) {
     return;
