--- chrome/browser/speech/chrome_speech_recognition_service.cc.orig	2026-12-12 11:01:29 UTC
+++ chrome/browser/speech/chrome_speech_recognition_service.cc
@@ -294,7 +294,7 @@ void ChromeSpeechRecognitionService::LaunchIfNotRunnin
 
   content::ServiceProcessHost::Options options;
   options.WithDisplayName(IDS_UTILITY_PROCESS_SPEECH_RECOGNITION_SERVICE_NAME);
-#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS) || BUILDFLAG(IS_BSD)
   // libsoda.so has to be dlopen()ed before the sandbox is engaged, so tell the
   // utility process which binary it is going to be asked to load below.
   options.WithExtraCommandLineSwitchKeyValues(
