--- ui/accessibility/ax_tree.cc.orig	2026-12-04 06:15:08 UTC
+++ ui/accessibility/ax_tree.cc
@@ -699,9 +699,9 @@ struct AXTreeUpdateState {
   // (crrev.com/c/2892259).
   const raw_ref<const AXTreeUpdate> pending_tree_update;
 
-#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN) || BUILDFLAG(IS_BSD)
   bool should_clear_extra_announcement_nodes = false;
-#endif  // BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN)
+#endif  // BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN) || BUILDFLAG(IS_BSD)
 
  private:
   PendingStructureChanges* GetPendingStructureChanges(AXNodeID node_id) const {
@@ -854,7 +854,7 @@ bool AXTree::ComputeNodeIsIgnoredChanged(
   return old_node_is_ignored != new_node_is_ignored;
 }
 
-#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN) || BUILDFLAG(IS_BSD)
 ExtraAnnouncementNodes::ExtraAnnouncementNodes(AXNode* root) {
   assertive_node_ = CreateNode("assertive", root);
   polite_node_ = CreateNode("polite", root);
@@ -887,7 +887,7 @@ std::unique_ptr<AXNode> ExtraAnnouncementNodes::Create
   node->SetData(data);
   return node;
 }
-#endif  // BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN)
+#endif  // BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN) || BUILDFLAG(IS_BSD)
 
 AXTree::AXTree() {
   // TODO(chrishall): should language_detection_manager be a member or pointer?
@@ -947,9 +947,9 @@ void AXTree::Destroy() {
 
 void AXTree::Destroy() {
   base::ElapsedThreadTimer timer;
-#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN) || BUILDFLAG(IS_BSD)
   ClearExtraAnnouncementNodes();
-#endif  // BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN)
+#endif  // BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN) || BUILDFLAG(IS_BSD)
 
   table_info_map_.clear();
   if (!root_)
@@ -1275,7 +1275,7 @@ bool AXTree::Unserialize(const AXTreeUpdate& update) {
     }
   }
 
-#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN) || BUILDFLAG(IS_BSD)
   if (update_state.should_clear_extra_announcement_nodes &&
       extra_announcement_nodes_) {
     // Notify observers and record both generated IDs for deletion before
@@ -1288,7 +1288,7 @@ bool AXTree::Unserialize(const AXTreeUpdate& update) {
     update_state.deleting_node_ids.insert(assertive_node.id());
     update_state.deleting_node_ids.insert(polite_node.id());
   }
-#endif  // BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN)
+#endif  // BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN) || BUILDFLAG(IS_BSD)
 
   // Notify observers of nodes that are about to change their ignored state or
   // their data. This must be done before applying any updates to the tree. This
@@ -1362,14 +1362,14 @@ bool AXTree::Unserialize(const AXTreeUpdate& update) {
   {
     ScopedTreeUpdateInProgressStateSetter tree_update_in_progress(*this);
 
-#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN) || BUILDFLAG(IS_BSD)
     // Reset extra announcement nodes before node_id_to_clear or UpdateNode can
     // free the previous root, keeping their parent pointers valid throughout.
     if (update_state.should_clear_extra_announcement_nodes &&
         extra_announcement_nodes_) {
       extra_announcement_nodes_.reset();
     }
-#endif  // BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN)
+#endif  // BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN) || BUILDFLAG(IS_BSD)
 
     // Update the tree data. Do not call `UpdateDataForTesting` since this
     // method should be used only for testing, but importantly, we want to defer
@@ -1778,19 +1778,19 @@ bool AXTree::ComputePendingChanges(const AXTreeUpdate&
   // Populate |update_state| with all of the changes that will be performed
   // on the tree during the update.
   int number_of_inline_textboxes = 0;
-#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN) || BUILDFLAG(IS_BSD)
   bool root_in_update = false;
-#endif  // BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN)
+#endif  // BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN) || BUILDFLAG(IS_BSD)
   for (const AXNodeData& new_data : update_state->pending_tree_update->nodes) {
     if (new_data.id == kInvalidAXNodeID) {
       RecordError(*update_state, "Node ID is invalid.");
       return false;
     }
-#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN) || BUILDFLAG(IS_BSD)
     if (root_ && new_data.id == root_->id()) {
       root_in_update = true;
     }
-#endif  // BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN)
+#endif  // BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN) || BUILDFLAG(IS_BSD)
     bool is_new_root =
         update_state->root_will_be_created && new_data.id == update.root_id;
     if (!ComputePendingChangesToNode(new_data, is_new_root, update_state)) {
@@ -1831,7 +1831,7 @@ bool AXTree::ComputePendingChanges(const AXTreeUpdate&
 
   update_state->pending_update_status = AXTreePendingStructureStatus::kComplete;
 
-#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN) || BUILDFLAG(IS_BSD)
   // Compute after pending_update_status is kComplete because
   // GetPendingDestroyNodeCount() checks that pending structure analysis ended.
   // Latch unconditionally so extra announcement nodes created during
@@ -1841,7 +1841,7 @@ bool AXTree::ComputePendingChanges(const AXTreeUpdate&
       update_state->GetPendingDestroyNodeCount(root_->id()) > 0) {
     update_state->should_clear_extra_announcement_nodes = true;
   }
-#endif  // BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN)
+#endif  // BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN) || BUILDFLAG(IS_BSD)
 
   return true;
 }
@@ -2281,7 +2281,7 @@ void AXTree::NotifyNodeAttributesWillChange(
                     new_data);
 }
 
-#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN) || BUILDFLAG(IS_BSD)
 void AXTree::ClearExtraAnnouncementNodes() {
   if (!extra_announcement_nodes_) {
     return;
@@ -2344,7 +2344,7 @@ void AXTree::CreateExtraAnnouncementNodes() {
     observer.OnAtomicUpdateFinished(this, /*root_changed=*/false, changes);
   }
 }
-#endif  // BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN)
+#endif  // BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN) || BUILDFLAG(IS_BSD)
 
 void AXTree::NotifyNodeAttributesHaveBeenChanged(
     AXNode* node,
