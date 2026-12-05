--- src/Controller/Src/Scanner/Scanner.cpp.orig	2026-11-13 08:55:16 UTC
+++ src/Controller/Src/Scanner/Scanner.cpp
@@ -207,7 +207,7 @@ void Scanner::EngineCallBackReceiver(EngineEventType e
 			    error == kSDIErrorDataSend ||
 			 	error == kSDIErrorInvalidResponse ||
 				error == kSDIErrorDeviceFatalError ||
-				error == kESErrorDeviceOpenError )
+				error == (SDIError) kESErrorDeviceOpenError )
 			{
 
 				SDI_TRACE_LOG("communication error occurs");
@@ -224,14 +224,14 @@ SDIError Scanner::Open()
 	SDIError err;
 	if (engine_) {
 		err = engine_->Open();
-		if(err != kSDIErrorNone){
+		if(err != kSDIErrorNone && err != kSDIErrorDeviceOpen){
 			return err;
 		}
 	}	
 
 	if (engineSecond_) {
 		err = engineSecond_->Open();
-		if(err != kSDIErrorNone){
+		if(err != kSDIErrorNone && err != kSDIErrorDeviceOpen){
 			return err;
 		}
 	}
