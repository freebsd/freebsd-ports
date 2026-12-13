--- ui/accessibility/ax_node.cc.orig	2026-12-02 00:03:02 UTC
+++ ui/accessibility/ax_node.cc
@@ -1585,7 +1585,7 @@ AXNode::GetExtraMacNodes() const {
   return &table_info->extra_mac_nodes;
 }
 
-#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN) || BUILDFLAG(IS_BSD)
 AXNode* AXNode::GetExtraAnnouncementNode(
     ax::mojom::AriaNotificationPriority priority_property) const {
   if (!tree_->extra_announcement_nodes()) {
@@ -1614,7 +1614,7 @@ bool AXNode::IsGenerated() const {
       GetRole() == ax::mojom::Role::kTableHeaderContainer;
   CHECK_EQ(is_generated_node, is_extra_mac_node_role,
            base::NotFatalUntil::M163);
-#elif BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN)
+#elif BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_WIN) || BUILDFLAG(IS_BSD)
   // On Linux and Windows, generated nodes are always children of the root, but
   // not necessarily the root tree.
   if (GetParent() && GetParent()->GetManager()) {
