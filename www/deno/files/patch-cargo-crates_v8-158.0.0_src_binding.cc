--- cargo-crates/v8-158.0.0/src/binding.cc.orig	2006-07-24 01:21:28 UTC
+++ cargo-crates/v8-158.0.0/src/binding.cc
@@ -10,6 +10,8 @@
 #include <span>
 #include <string_view>
 #include <thread>
+#include <unordered_map>
+#include <unordered_set>
 #include <vector>
 
 #include "cppgc/allocation.h"
@@ -29,14 +31,26 @@
 #include "v8-platform.h"
 #include "v8-profiler.h"
 #include "v8.h"
-#include "v8/src/execution/isolate-inl.h"
-#include "v8/src/execution/isolate.h"
-#include "v8/src/execution/microtask-queue.h"
-#include "v8/src/flags/flags.h"
-#include "v8/src/heap/base-page.h"
-#include "v8/src/heap/memory-chunk-inl.h"
-#include "v8/src/libplatform/default-platform.h"
+// For building against the public API of the V8 of lang/v8 on FreeBSD, whose
+// internal headers are not installed: what used them is done below with the
+// public API instead, or left out (see each "public API only").
 
+// For building against the V8 of lang/v8 on FreeBSD, which can be newer than
+// the one this crate was made for.  V8 15.9 removed the old indexed property
+// callbacks, giving their names to the V2 ones, and Data() of the callback
+// infos, whose replacement DataV2() returns a v8::Data.
+#if V8_MAJOR_VERSION > 15 || (V8_MAJOR_VERSION == 15 && V8_MINOR_VERSION >= 9)
+namespace v8 {
+using IndexedPropertyGetterCallbackV2 = IndexedPropertyGetterCallback;
+using IndexedPropertyQueryCallbackV2 = IndexedPropertyQueryCallback;
+using IndexedPropertyDeleterCallbackV2 = IndexedPropertyDeleterCallback;
+using IndexedPropertyDescriptorCallbackV2 = IndexedPropertyDescriptorCallback;
+}  // namespace v8
+#define RUSTY_V8_CALLBACK_DATA(info) ((info).DataV2().As<v8::Value>())
+#else
+#define RUSTY_V8_CALLBACK_DATA(info) ((info).Data())
+#endif
+
 using namespace support;
 
 // TODO(bartlomieju): ideally we could ignore only some of the deprecated APIs
@@ -144,81 +158,29 @@ extern "C" bool v8__V8__IsSandboxEnabled() {
   return v8::internal::SandboxIsEnabled();
 }
 
-namespace {
-
-// Returns the isolate whose heap holds `value`, or nullptr if `value` is a Smi
-// or lives in read-only or writable shared space. Those spaces belong to an
-// isolate group rather than to an isolate.
-const v8::internal::Isolate* MaybeGetIsolate(v8::internal::Address value) {
-  namespace i = v8::internal;
-  if (!i::Internals::HasHeapObjectTag(value)) return nullptr;
-  const i::MemoryChunk* chunk = i::MemoryChunk::FromAddress(value);
-  if (chunk->InReadOnlySpace() || chunk->InWritableSharedSpace()) {
-    return nullptr;
-  }
-  return i::Isolate::FromHeap(chunk->MetadataNoIsolateCheck()->heap());
-}
-
-// Returns whether two heap objects belong to the same isolate group. Each
-// group has its own pointer compression cage when there can be more than one
-// group; otherwise all isolates are in the same group.
-bool InSameIsolateGroup(v8::internal::Address a, v8::internal::Address b) {
-#ifdef V8_COMPRESS_POINTERS_IN_MULTIPLE_CAGES
-  namespace i = v8::internal;
-  constexpr i::Address kCageMask = ~(i::kPtrComprCageBaseAlignment - 1);
-  return (a & kCageMask) == (b & kCageMask);
-#else
-  return true;
-#endif
-}
-
-}  // namespace
-
 extern "C" {
 
+// Public API only: which isolate a value belongs to is known only from the
+// heap of V8.  These serve checks of the Rust side that run only in debug
+// builds (scope::check_handle), so the values are taken to be compatible.
 const v8::Isolate* v8__Data__MaybeGetIsolate(const v8::Data& self) {
-  namespace i = v8::internal;
-  return reinterpret_cast<const v8::Isolate*>(
-      MaybeGetIsolate(i::ValueHelper::ValueAsAddress(&self)));
+  return nullptr;
 }
 
-// Smis can be used in any isolate, read-only and writable shared space values
-// in any isolate of the group they belong to, and all other values only in the
-// isolate whose heap holds them.
 bool v8__Data__IsCompatibleWithIsolate(const v8::Data& self,
                                        const v8::Isolate& isolate) {
-  namespace i = v8::internal;
-  i::Address value = i::ValueHelper::ValueAsAddress(&self);
-  if (!i::Internals::HasHeapObjectTag(value)) return true;
-  const i::Isolate* i_isolate = reinterpret_cast<const i::Isolate*>(&isolate);
-  if (!InSameIsolateGroup(value, i_isolate->cage_base())) return false;
-  const i::Isolate* owner = MaybeGetIsolate(value);
-  return owner == nullptr || owner == i_isolate;
+  return true;
 }
 
-// Returns whether `self` can be used in an isolate that `other` can be used
-// in. When neither value identifies an isolate, only their groups are
-// compared.
 bool v8__Data__IsCompatibleWith(const v8::Data& self, const v8::Data& other) {
-  namespace i = v8::internal;
-  i::Address a = i::ValueHelper::ValueAsAddress(&self);
-  i::Address b = i::ValueHelper::ValueAsAddress(&other);
-  if (!i::Internals::HasHeapObjectTag(a) ||
-      !i::Internals::HasHeapObjectTag(b)) {
-    return true;
-  }
-  if (!InSameIsolateGroup(a, b)) return false;
-  const i::Isolate* owner_a = MaybeGetIsolate(a);
-  const i::Isolate* owner_b = MaybeGetIsolate(b);
-  return owner_a == nullptr || owner_b == nullptr || owner_a == owner_b;
+  return true;
 }
 
+// Public API only: V8 prints its help without the usage (none in Deno) and
+// returns instead of exiting, after which Deno exits itself.
 void v8__V8__SetFlagsFromCommandLine(int* argc, char** argv,
                                      const char* usage) {
-  namespace i = v8::internal;
-  using HelpOptions = i::FlagList::HelpOptions;
-  HelpOptions help_options = HelpOptions(HelpOptions::kExit, usage);
-  i::FlagList::SetFlagsFromCommandLine(argc, argv, true, help_options);
+  v8::V8::SetFlagsFromCommandLine(argc, argv, true);
 }
 
 void v8__V8__SetFlagsFromString(const char* flags, size_t length) {
@@ -2654,11 +2616,34 @@ const v8::Value* v8__Context__GetContinuationPreserved
   return local_to_ptr(value.As<v8::Value>());
 }
 
+// Public API only: the isolate of each queue made here is recorded, for
+// v8__MicrotaskQueue__BelongsTo.  Never destroyed, as threads may still use
+// it while the process exits.
+struct MicrotaskQueueIsolates {
+  std::mutex mutex;
+  std::unordered_map<const v8::MicrotaskQueue*, const v8::Isolate*> map;
+
+  static MicrotaskQueueIsolates& Get() {
+    static auto* instance = new MicrotaskQueueIsolates;
+    return *instance;
+  }
+};
+
 class RustyMicrotaskQueueHandle {
  public:
   RustyMicrotaskQueueHandle(v8::Isolate* isolate, v8::MicrotasksPolicy policy)
-      : queue_(v8::MicrotaskQueue::New(isolate, policy)) {}
+      : queue_(v8::MicrotaskQueue::New(isolate, policy)) {
+    auto& registry = MicrotaskQueueIsolates::Get();
+    std::lock_guard<std::mutex> lock(registry.mutex);
+    registry.map[queue_.Get()] = isolate;
+  }
 
+  ~RustyMicrotaskQueueHandle() {
+    auto& registry = MicrotaskQueueIsolates::Get();
+    std::lock_guard<std::mutex> lock(registry.mutex);
+    registry.map.erase(queue_.Get());
+  }
+
   v8::MicrotaskQueue* Get() const { return queue_.Get(); }
 
  private:
@@ -2685,19 +2670,15 @@ void v8__MicrotaskQueue__PerformCheckpoint(v8::Isolate
   self->PerformCheckpoint(isolate);
 }
 
-// Returns whether `self` is one of `isolate`'s microtask queues. Only the
-// queues of `isolate` are looked at, never `self`, which may belong to
-// another isolate.
+// Returns whether `self` is one of `isolate`'s microtask queues.  Public API
+// only: that is known of the queues made by v8__MicrotaskQueueHandle__New,
+// not of the default queue of an isolate, which is taken to belong.
 bool v8__MicrotaskQueue__BelongsTo(const v8::MicrotaskQueue* self,
                                    v8::Isolate* isolate) {
-  namespace i = v8::internal;
-  const i::MicrotaskQueue* queue = static_cast<const i::MicrotaskQueue*>(self);
-  i::Isolate* i_isolate = reinterpret_cast<i::Isolate*>(isolate);
-  if (queue == i_isolate->default_microtask_queue()) return true;
-  for (const auto& weak : i_isolate->microtask_queues()) {
-    if (weak.Get() == queue) return true;
-  }
-  return false;
+  auto& registry = MicrotaskQueueIsolates::Get();
+  std::lock_guard<std::mutex> lock(registry.mutex);
+  auto it = registry.map.find(self);
+  return it == registry.map.end() || it->second == isolate;
 }
 
 bool v8__MicrotaskQueue__IsRunningMicrotasks(v8::MicrotaskQueue* self) {
@@ -2966,14 +2947,14 @@ function_callback_info_parts_t v8__FunctionCallbackInf
   return {
       self.GetIsolate(),
       *reinterpret_cast<void**>(&rv),
-      local_to_ptr(self.Data()),
+      local_to_ptr(RUSTY_V8_CALLBACK_DATA(self)),
       self.Length(),
   };
 }
 
 const v8::Value* v8__FunctionCallbackInfo__Data(
     const v8::FunctionCallbackInfo<v8::Value>& self) {
-  return local_to_ptr(self.Data());
+  return local_to_ptr(RUSTY_V8_CALLBACK_DATA(self));
 }
 
 const v8::Value* v8__FunctionCallbackInfo__NewTarget(
@@ -3014,7 +2995,7 @@ const v8::Value* v8__PropertyCallbackInfo__Data(
 
 const v8::Value* v8__PropertyCallbackInfo__Data(
     const v8::PropertyCallbackInfo<v8::Value>& self) {
-  return local_to_ptr(self.Data());
+  return local_to_ptr(RUSTY_V8_CALLBACK_DATA(self));
 }
 
 const v8::Object* v8__PropertyCallbackInfo__Holder(
@@ -3689,20 +3670,150 @@ class CustomTaskRunner final : public v8::TaskRunner {
   v8::Isolate* isolate_;
 };
 
-// Platform subclass that wraps each isolate's TaskRunner to notify Rust
+// Public API only: v8::platform::DefaultPlatform, from which the platforms
+// below derived, is declared in an internal header.  They wrap one made by
+// v8::platform::NewDefaultPlatform() instead, forwarding every method of
+// v8::Platform to it (to be checked against include/v8-platform.h whenever V8
+// is updated: a method left out would silently get the default of
+// v8::Platform).  The functions of libplatform that take a platform cast it
+// to DefaultPlatform: they are given the wrapped one (UnwrapPlatform()).
+// The ForwardingPlatforms that exist; never destroyed, as threads may still
+// use it while the process exits.
+struct ForwardingPlatforms {
+  std::mutex mutex;
+  std::unordered_set<const v8::Platform*> set;
+
+  static ForwardingPlatforms& Get() {
+    static auto* instance = new ForwardingPlatforms;
+    return *instance;
+  }
+};
+
+class ForwardingPlatform : public v8::Platform {
+ public:
+  explicit ForwardingPlatform(std::unique_ptr<v8::Platform> wrapped)
+      : wrapped_(std::move(wrapped)) {
+    auto& registry = ForwardingPlatforms::Get();
+    std::lock_guard<std::mutex> lock(registry.mutex);
+    registry.set.insert(this);
+  }
+
+  ~ForwardingPlatform() override {
+    auto& registry = ForwardingPlatforms::Get();
+    std::lock_guard<std::mutex> lock(registry.mutex);
+    registry.set.erase(this);
+  }
+
+  v8::Platform* wrapped() const { return wrapped_.get(); }
+
+  static std::unique_ptr<v8::Platform> NewDefault(
+      int thread_pool_size, v8::platform::IdleTaskSupport idle_task_support) {
+    return v8::platform::NewDefaultPlatform(
+        thread_pool_size, idle_task_support,
+        v8::platform::InProcessStackDumping::kDisabled, nullptr);
+  }
+
+  v8::PageAllocator* GetPageAllocator() override {
+    return wrapped_->GetPageAllocator();
+  }
+  v8::ThreadIsolatedAllocator* GetThreadIsolatedAllocator() override {
+    return wrapped_->GetThreadIsolatedAllocator();
+  }
+  size_t GetZeroSegmentSize() override {
+    return wrapped_->GetZeroSegmentSize();
+  }
+  void OnCriticalMemoryPressure() override {
+    wrapped_->OnCriticalMemoryPressure();
+  }
+  int NumberOfWorkerThreads() override {
+    return wrapped_->NumberOfWorkerThreads();
+  }
+  std::shared_ptr<v8::TaskRunner> GetForegroundTaskRunner(
+      v8::Isolate* isolate, v8::TaskPriority priority) override {
+    return wrapped_->GetForegroundTaskRunner(isolate, priority);
+  }
+  bool IdleTasksEnabled(v8::Isolate* isolate) override {
+    return wrapped_->IdleTasksEnabled(isolate);
+  }
+  std::unique_ptr<v8::ScopedBoostablePriority> CreateBoostablePriorityScope()
+      override {
+    return wrapped_->CreateBoostablePriorityScope();
+  }
+  std::unique_ptr<v8::ScopedBlockingCall> CreateBlockingScope(
+      v8::BlockingType blocking_type) override {
+    return wrapped_->CreateBlockingScope(blocking_type);
+  }
+  double MonotonicallyIncreasingTime() override {
+    return wrapped_->MonotonicallyIncreasingTime();
+  }
+  int64_t CurrentClockTimeMilliseconds() override {
+    return wrapped_->CurrentClockTimeMilliseconds();
+  }
+  double CurrentClockTimeMillis() override {
+    return wrapped_->CurrentClockTimeMillis();
+  }
+  double CurrentClockTimeMillisecondsHighResolution() override {
+    return wrapped_->CurrentClockTimeMillisecondsHighResolution();
+  }
+  StackTracePrinter GetStackTracePrinter() override {
+    return wrapped_->GetStackTracePrinter();
+  }
+  v8::TracingController* GetTracingController() override {
+    return wrapped_->GetTracingController();
+  }
+  void DumpWithoutCrashing() override { wrapped_->DumpWithoutCrashing(); }
+  v8::HighAllocationThroughputObserver* GetHighAllocationThroughputObserver()
+      override {
+    return wrapped_->GetHighAllocationThroughputObserver();
+  }
+
+ protected:
+  // Through the public methods that call these on the wrapped platform
+  std::unique_ptr<v8::JobHandle> CreateJobImpl(
+      v8::TaskPriority priority, std::unique_ptr<v8::JobTask> job_task,
+      const v8::SourceLocation& location) override {
+    return wrapped_->CreateJob(priority, std::move(job_task), location);
+  }
+  void PostTaskOnWorkerThreadImpl(v8::TaskPriority priority,
+                                  std::unique_ptr<v8::Task> task,
+                                  const v8::SourceLocation& location) override {
+    wrapped_->PostTaskOnWorkerThread(priority, std::move(task), location);
+  }
+  void PostDelayedTaskOnWorkerThreadImpl(
+      v8::TaskPriority priority, std::unique_ptr<v8::Task> task,
+      double delay_in_seconds, const v8::SourceLocation& location) override {
+    wrapped_->PostDelayedTaskOnWorkerThread(priority, std::move(task),
+                                            delay_in_seconds, location);
+  }
+
+ private:
+  std::unique_ptr<v8::Platform> wrapped_;
+};
+
+// The DefaultPlatform that libplatform's functions expect: the one that
+// `platform` wraps, if it is a ForwardingPlatform.
+v8::Platform* UnwrapPlatform(v8::Platform* platform) {
+  auto& registry = ForwardingPlatforms::Get();
+  std::lock_guard<std::mutex> lock(registry.mutex);
+  if (registry.set.count(platform) == 0) return platform;
+  return static_cast<ForwardingPlatform*>(platform)->wrapped();
+}
+
+// Platform that wraps each isolate's TaskRunner to notify Rust
 // when foreground tasks are posted. Follows the inspector API pattern.
 //
 // NotifyIsolateShutdown is NOT intercepted here because it is not virtual
 // on DefaultPlatform — V8's free function does static_cast<DefaultPlatform*>
 // and calls it directly, bypassing any override. Isolate cleanup must be
 // handled on the Rust side (e.g. in the isolate's Drop impl).
-class CustomPlatform : public v8::platform::DefaultPlatform {
+class CustomPlatform : public ForwardingPlatform {
   using IdleTaskSupport = v8::platform::IdleTaskSupport;
 
  public:
   CustomPlatform(int thread_pool_size, IdleTaskSupport idle_task_support,
                  bool unprotected, void* context)
-      : DefaultPlatform(thread_pool_size, idle_task_support),
+      : ForwardingPlatform(
+            NewDefault(thread_pool_size, idle_task_support)),
         unprotected_(unprotected),
         context_(context) {}
 
@@ -3715,7 +3826,8 @@ class CustomPlatform : public v8::platform::DefaultPla
 
   std::shared_ptr<v8::TaskRunner> GetForegroundTaskRunner(
       v8::Isolate* isolate, v8::TaskPriority priority) override {
-    auto original = DefaultPlatform::GetForegroundTaskRunner(isolate, priority);
+    auto original =
+        ForwardingPlatform::GetForegroundTaskRunner(isolate, priority);
     std::lock_guard<std::mutex> lock(mutex_);
     auto key = std::make_pair(isolate, priority);
     auto it = runners_.find(key);
@@ -3735,7 +3847,7 @@ class CustomPlatform : public v8::platform::DefaultPla
   // threads in Deno).
   v8::ThreadIsolatedAllocator* GetThreadIsolatedAllocator() override {
     if (unprotected_) return nullptr;
-    return DefaultPlatform::GetThreadIsolatedAllocator();
+    return ForwardingPlatform::GetThreadIsolatedAllocator();
   }
 
  private:
@@ -3751,20 +3863,14 @@ class CustomPlatform : public v8::platform::DefaultPla
       runners_;
 };
 
-class UnprotectedDefaultPlatform : public v8::platform::DefaultPlatform {
+class UnprotectedDefaultPlatform : public ForwardingPlatform {
   using IdleTaskSupport = v8::platform::IdleTaskSupport;
-  using InProcessStackDumping = v8::platform::InProcessStackDumping;
-  using PriorityMode = v8::platform::PriorityMode;
-  using TracingController = v8::TracingController;
 
  public:
-  explicit UnprotectedDefaultPlatform(
-      int thread_pool_size, IdleTaskSupport idle_task_support,
-      std::unique_ptr<TracingController> tracing_controller = {},
-      PriorityMode priority_mode = PriorityMode::kDontApply)
-      : v8::platform::DefaultPlatform(thread_pool_size, idle_task_support,
-                                      std::move(tracing_controller),
-                                      priority_mode) {}
+  explicit UnprotectedDefaultPlatform(int thread_pool_size,
+                                      IdleTaskSupport idle_task_support)
+      : ForwardingPlatform(
+            NewDefault(thread_pool_size, idle_task_support)) {}
 
   v8::ThreadIsolatedAllocator* GetThreadIsolatedAllocator() override {
     // DefaultThreadIsolatedAllocator is PKU protected
@@ -3822,19 +3928,20 @@ bool v8__Platform__PumpMessageLoop(v8::Platform* platf
 bool v8__Platform__PumpMessageLoop(v8::Platform* platform, v8::Isolate* isolate,
                                    bool wait_for_work) {
   return v8::platform::PumpMessageLoop(
-      platform, isolate,
+      UnwrapPlatform(platform), isolate,
       wait_for_work ? v8::platform::MessageLoopBehavior::kWaitForWork
                     : v8::platform::MessageLoopBehavior::kDoNotWait);
 }
 
 void v8__Platform__RunIdleTasks(v8::Platform* platform, v8::Isolate* isolate,
                                 double idle_time_in_seconds) {
-  v8::platform::RunIdleTasks(platform, isolate, idle_time_in_seconds);
+  v8::platform::RunIdleTasks(UnwrapPlatform(platform), isolate,
+                             idle_time_in_seconds);
 }
 
 void v8__Platform__NotifyIsolateShutdown(v8::Platform* platform,
                                          v8::Isolate* isolate) {
-  v8::platform::NotifyIsolateShutdown(platform, isolate);
+  v8::platform::NotifyIsolateShutdown(UnwrapPlatform(platform), isolate);
 }
 
 void v8__Platform__DELETE(v8::Platform* self) { delete self; }
@@ -5344,6 +5451,19 @@ size_t simdutf__convert_utf16be_to_utf8(const char16_t
 size_t simdutf__convert_utf16be_to_utf8(const char16_t* input, size_t length,
                                         char* output) {
   return simdutf::convert_utf16be_to_utf8(input, length, output);
+}
+
+simdutf__result simdutf__convert_utf8_to_utf16be_with_errors(const char* input,
+                                                             size_t length,
+                                                             char16_t* output) {
+  return to_ffi_result(
+      simdutf::convert_utf8_to_utf16be_with_errors(input, length, output));
+}
+
+simdutf__result simdutf__convert_utf16be_to_utf8_with_errors(
+    const char16_t* input, size_t length, char* output) {
+  return to_ffi_result(
+      simdutf::convert_utf16be_to_utf8_with_errors(input, length, output));
 }
 
 // --- Conversion: UTF-8 <-> Latin-1 ---
