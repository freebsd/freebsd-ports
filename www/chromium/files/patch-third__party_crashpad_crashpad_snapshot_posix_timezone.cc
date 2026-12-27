--- third_party/crashpad/crashpad/snapshot/posix/timezone.cc.orig	2026-12-22 13:31:19 UTC
+++ third_party/crashpad/crashpad/snapshot/posix/timezone.cc
@@ -49,6 +49,13 @@ void TimeZone(const timeval& snapshot_time,
   // in the probes below. If tzname[1] is set to a bogus value, assume the
   // timezone does not actually use daylight saving time.
   if (daylight && strncmp(tzname[1], "_TZif", 5) != 0) {
+#elif BUILDFLAG(IS_FREEBSD)
+  // FreeBSD declares `daylight` only under _XOPEN_SOURCE semantics, and
+  // releases before 15.0 do not declare it at all. Entering the probe loop
+  // unconditionally is equivalent: the loop derives the daylight saving
+  // status from tm_isdst, while `daylight` is only a hint that may be set
+  // without a transition occurring within a year of |local|.
+  {
 #else
   if (daylight) {
 #endif
