--- src/renderer/AsyncResourceManager.hpp.orig	2026-11-01 18:12:21 UTC
+++ src/renderer/AsyncResourceManager.hpp
@@ -26,9 +26,9 @@ class CAsyncResourceManager {
     // Improvement idea: Make a wrapper object that is returned when requesting and contains the resource id. Then we can unload with RAII.
 
     // Those are hash functions that return the id for a requested resource.
-    static ResourceID resourceIDForTextRequest(const CTextResource::STextResourceData& s);
+    static ResourceID resourceIDForTextRequest(const Hyprgraphics::CTextResource::STextResourceData& s);
     // Consumer needs to increment the revision parameter to get a new command evaluation.
-    static ResourceID resourceIDForTextCmdRequest(const CTextResource::STextResourceData& s, size_t revision);
+    static ResourceID resourceIDForTextCmdRequest(const Hyprgraphics::CTextResource::STextResourceData& s, size_t revision);
     // Image paths may be file system links, thus this function supports a revision parameter that gets factored into the resource id.
     static ResourceID resourceIDForImageRequest(const std::string& path, size_t revision);
     static ResourceID resourceIDForScreencopy(const std::string& port);
@@ -41,9 +41,9 @@ class CAsyncResourceManager {
     CAsyncResourceManager()  = default;
     ~CAsyncResourceManager() = default;
 
-    ResourceID requestText(const CTextResource::STextResourceData& params, const AWP<IWidget>& widget);
+    ResourceID requestText(const Hyprgraphics::CTextResource::STextResourceData& params, const AWP<IWidget>& widget);
     // Same as requestText but substitute the text with what launching sh -c request.text returns.
-    ResourceID    requestTextCmd(const CTextResource::STextResourceData& params, size_t revision, const AWP<IWidget>& widget);
+    ResourceID    requestTextCmd(const Hyprgraphics::CTextResource::STextResourceData& params, size_t revision, const AWP<IWidget>& widget);
     ResourceID    requestImage(const std::string& path, size_t revision, const AWP<IWidget>& widget);
 
     ASP<CTexture> getAssetByID(ResourceID id);
@@ -63,7 +63,7 @@ class CAsyncResourceManager {
     // Makes sure the widgets onAssetCallback function gets called.
     bool request(ResourceID id, const AWP<IWidget>& widget);
     // Adds a new resource to m_resources and passes it to m_gatherer.
-    void enqueue(ResourceID resourceID, const ASP<IAsyncResource>& resource, const AWP<IWidget>& widget);
+    void enqueue(ResourceID resourceID, const ASP<Hyprgraphics::IAsyncResource>& resource, const AWP<IWidget>& widget);
     // Callback for finished resources.
     // Copies the resources cairo surface to a GL_TEXTURE_2D and sets it in the asset map.
     // Removes the entry in m_resources.
