--- components/startup_metric_utils/browser/startup_metric_utils.cc.orig	2026-12-02 00:03:02 UTC
+++ components/startup_metric_utils/browser/startup_metric_utils.cc
@@ -35,11 +35,11 @@
 #elif BUILDFLAG(IS_MAC)
 #include <mach/mach.h>
 #include <mach/task.h>
-#elif BUILDFLAG(IS_LINUX)
+#elif BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 #include <sys/resource.h>
 #endif
 
-#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 namespace {
 
 // These values are taken from the
@@ -301,7 +301,7 @@ BrowserStartupMetricRecorder::GetHardFaultCountForCurr
   }
   return base::saturated_cast<uint32_t>(events_info.pageins);
 }
-#elif BUILDFLAG(IS_LINUX)
+#elif BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 std::optional<uint32_t>
 BrowserStartupMetricRecorder::GetHardFaultCountForCurrentProcess() {
   struct rusage usage;
@@ -600,7 +600,7 @@ void BrowserStartupMetricRecorder::RecordBrowserWindow
     return;
   }
   is_first_call = false;
-#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   // Mirror Startup.BrowserMessageLoopStartHardFault{Count,Bytes} at the first
   // paint checkpoint (using a higher 1M cap for Count to avoid saturation).
   // We record this unconditionally (even if ShouldLogStartupHistogram() is
@@ -638,7 +638,7 @@ void BrowserStartupMetricRecorder::RecordHardFaultHist
 }
 
 void BrowserStartupMetricRecorder::RecordHardFaultHistogram() {
-#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   DCHECK_EQ(UNDETERMINED_STARTUP_TEMPERATURE, g_startup_temperature);
 
   const std::optional<uint32_t> hard_fault_count =
